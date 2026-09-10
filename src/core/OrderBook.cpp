#include <vector>
#include <string>
#include <algorithm>
#include <vector>
std::vector<std::string> OrderBook::getKnownProducts() const {
    std::vector<std::string> products;
    for (const auto& [id, node] : orderLookup) {
        if (std::find(products.begin(), products.end(), node->order.product) == products.end()) {
            products.push_back(node->order.product);
        }
    }
    return products;
}

std::vector<Order> OrderBook::getOrders(OrderBookType type, const std::string& product, const std::string& timestamp) const {
    std::vector<Order> result;
    for (const auto& [id, node] : orderLookup) {
        if (node->order.type == type && node->order.product == product) {
            result.push_back(node->order);
        }
    }
    return result;
}

double OrderBook::getHighPrice(const std::vector<Order>& orders) {
    if (orders.empty()) return 0.0;
    double maxPrice = orders[0].price;
    for (const auto& o : orders) {
        if (o.price > maxPrice) maxPrice = o.price;
    }
    return maxPrice;
}

double OrderBook::getLowPrice(const std::vector<Order>& orders) {
    if (orders.empty()) return 0.0;
    double minPrice = orders[0].price;
    for (const auto& o : orders) {
        if (o.price < minPrice) minPrice = o.price;
    }
    return minPrice;
}
#include "OrderBook.h"
#include <stdexcept>
#include <cmath>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
std::vector<std::string> OrderBook::getKnownProducts() const {
    std::vector<std::string> products;
    for (const auto& [id, node] : orderLookup) {
        if (std::find(products.begin(), products.end(), node->order.product) == products.end()) {
            products.push_back(node->order.product);
        }
    }
    return products;
}

std::vector<Order> OrderBook::getOrders(OrderBookType type, const std::string& product, const std::string& timestamp) const {
    std::vector<Order> result;
    for (const auto& [id, node] : orderLookup) {
        if (node->order.type == type && node->order.product == product) {
            result.push_back(node->order);
        }
    }
    return result;
}

double OrderBook::getHighPrice(const std::vector<Order>& orders) {
    if (orders.empty()) return 0.0;
    double maxPrice = orders[0].price;
    for (const auto& o : orders) {
        if (o.price > maxPrice) maxPrice = o.price;
    }
    return maxPrice;
}

double OrderBook::getLowPrice(const std::vector<Order>& orders) {
    if (orders.empty()) return 0.0;
    double minPrice = orders[0].price;
    for (const auto& o : orders) {
        if (o.price < minPrice) minPrice = o.price;
    }
    return minPrice;
}

OrderBook::OrderBook()
{
    // bidLevels and askLevels are value-initialized to empty levels (head/tail = nullptr)
}

OrderBook::~OrderBook()
{
    // The object pool will release all nodes automatically when it goes out of scope.
    // However, we clear the lookup map to avoid any dangling pointers (though none exist).
    orderLookup.clear();
}

void OrderBook::insertOrder(const Order &order)
{
    // Debug output
    std::cout << "Inserting order: id=" << order.id << ", price=" << order.price << ", amount=" << order.amount << std::endl;
    // Determine which side (bid or ask)
    // Validate order fields
    if (order.amount == 0)
    {
        throw std::invalid_argument("Order amount cannot be zero");
    }
    if (order.price < 0.01 || order.price > 1000.0)
    {
        throw std::out_of_range("Order price out of bounds");
    }
    std::array<PriceLevel, PRICE_GRID_SIZE> &levels =
        (order.type == OrderBookType::bid) ? bidLevels : askLevels;
    size_t idx = priceToIndex(order.price);
    PriceLevel &level = levels[idx];
    OrderNode *newNode = nodePool.allocate();
    if (!newNode)
    {
        throw std::runtime_error("Order node pool exhausted");
    }
    newNode->order = order;
    newNode->prev = level.tail;
    newNode->next = nullptr;
    if (level.tail)
    {
        level.tail->next = newNode;
        level.tail = newNode;
    }
    else
    {
        level.head = level.tail = newNode;
    }
    orderLookup[order.id] = newNode;
}

bool OrderBook::removeOrder(uint64_t orderId)
{
    // Debug output
    std::cout << "Removing order: id=" << orderId << std::endl;

    auto it = orderLookup.find(orderId);
    if (it == orderLookup.end())
    {
        std::cerr << "OrderBook: Attempted to remove non-existent orderId " << orderId << std::endl;
        return false;
    }

    OrderNode *node = it->second;
    OrderBookType side = node->order.type;
    size_t idx = priceToIndex(node->order.price);
    std::cout << "removeOrder: node=" << node << " prev=" << node->prev << " next=" << node->next << std::endl;
    // Remove node from its price level
    PriceLevel &level = (side == OrderBookType::bid) ? bidLevels[idx] : askLevels[idx];
    if (node->prev && node->prev != node) {
        node->prev->next = node->next;
        std::cout << "Updated prev->next to " << node->next << std::endl;
    } else {
        // Node is the head
        level.head = node->next;
        std::cout << "Updated level.head to " << node->next << std::endl;
    }
    if (node->next && node->next != node) {
        node->next->prev = node->prev;
        std::cout << "Updated next->prev to " << node->prev << std::endl;
    } else {
        // Node is the tail
        level.tail = node->prev;
        std::cout << "Updated level.tail to " << node->prev << std::endl;
    }
    // Deallocate node and erase from map
    nodePool.deallocate(node);
    orderLookup.erase(it);
    std::cout << "Order removed and node deallocated." << std::endl;
    return true;
}

OrderNode *OrderBook::findOrder(uint64_t orderId)
{
    // Debug output
    std::cout << "Finding order: id=" << orderId << std::endl;
    auto it = orderLookup.find(orderId);
    return (it != orderLookup.end()) ? it->second : nullptr;
}

OrderNode *OrderBook::bestBid() const
{
    // Debug output
    std::cout << "Finding best bid..." << std::endl;
    // Bids are sorted in descending price; search from highest index downward
    for (int i = PRICE_GRID_SIZE - 1; i >= 0; --i)
    {
        if (bidLevels[i].head != nullptr)
        {
            return bidLevels[i].head;
        }
    }
    return nullptr; // no bids
}

OrderNode *OrderBook::bestAsk() const
{
    // Asks are sorted in ascending price; search from lowest index upward
    for (size_t i = 0; i < PRICE_GRID_SIZE; ++i)
    {
        if (askLevels[i].head != nullptr)
        {
            return askLevels[i].head;
        }
    }
    return nullptr; // no asks
}

size_t OrderBook::priceToIndex(double price)
{
    // Convert price to cents (0.01 increments) and round to nearest integer
    int idx = static_cast<int>(price * 100.0 + 0.5);
    if (idx < 0 || idx >= PRICE_GRID_SIZE)
    {
        std::cerr << "OrderBook: Price " << price << " out of grid bounds." << std::endl;
        throw std::out_of_range("Price out of grid bounds");
    }
    return static_cast<size_t>(idx);
}