#pragma once
#include "Order.h"
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>
struct OrderNode {
    Order order{};
    OrderNode* prev{};
    OrderNode* next{};
};
struct PriceLevel { OrderNode* head{}; OrderNode* tail{}; WideQuantity total{}; };
class OrderNodePool {
public:
    static constexpr size_t POOL_SIZE = 65536;
    OrderNodePool();
    OrderNode* allocate();
    void deallocate(OrderNode* node) noexcept;
    OrderNodePool(const OrderNodePool&) = delete;
    OrderNodePool& operator=(const OrderNodePool&) = delete;
private:
    std::unique_ptr<OrderNode[]> pool;
    OrderNode* freeList{};
};
// One instrument, single writer. Sparse levels preserve eight-decimal prices.
class OrderBook {
public:
    explicit OrderBook(std::string product = {});
    OrderBook(const OrderBook&) = delete;
    OrderBook& operator=(const OrderBook&) = delete;
    bool accepts(const Order& order) const;
    bool insertOrder(const Order& order);
    bool removeOrder(uint64_t orderId);
    bool reduceOrder(uint64_t orderId, Quantity fill);
    OrderNode* findOrder(uint64_t orderId) const;
    OrderNode* bestBid() const;
    OrderNode* bestAsk() const;
    size_t size() const { return orderLookup.size(); }
    const std::string& instrument() const { return product_; }
    std::vector<Order> orders() const;
    std::vector<std::string> getKnownProducts() const;
    std::vector<Order> getOrders(OrderBookType type, const std::string& product, const std::string& timestamp = {}) const;
    static Price getHighPrice(const std::vector<Order>& orders);
    static Price getLowPrice(const std::vector<Order>& orders);
    void swap(OrderBook& other) noexcept;
private:
    std::string product_;
    std::map<Price, PriceLevel> bidLevels, askLevels;
    std::unordered_map<uint64_t, OrderNode*> orderLookup;
    std::unique_ptr<OrderNodePool> nodePool;
};
