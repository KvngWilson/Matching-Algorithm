// OrderBook.h
// Maintains price levels and orders for a single product
// Supports add, cancel, match, and query operations
// Used by matching engine core and persistence modules
#pragma once

#include <cstdint>
#include <array>
#include <unordered_map>
#include "Event.h"
#include "Order.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <vector>
#include <string>

// Constants for price grid granularity
constexpr int PRICE_GRID_SIZE = 100000; // e.g., 0.01 increments up to 1,000.00

struct OrderNode
{
    Order order{}; // Use default constructor for Order
    OrderNode *prev = nullptr;
    OrderNode *next = nullptr;
};

struct PriceLevel
{
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
};

// Simple fixed-size object pool for OrderNode
class OrderNodePool
{
public:
    static constexpr size_t POOL_SIZE = 65536;
    OrderNodePool() : freeList(nullptr), pool{}
    {
        // Link all nodes into free list
        for (size_t i = 0; i < POOL_SIZE - 1; ++i)
        {
            pool[i].next = &pool[i + 1];
        }
        pool[POOL_SIZE - 1].next = nullptr;
        freeList = &pool[0];
    }

    OrderNode *allocate()
    {
        if (!freeList)
            return nullptr; // Out of memory
        OrderNode *node = freeList;
        freeList = freeList->next;
        node->prev = nullptr;
        node->next = nullptr;
        std::cout << "OrderNodePool: Allocated node " << node << std::endl;
        return node;
    }

    void deallocate(OrderNode *node)
    {
        node->prev = nullptr;
        node->next = freeList;
        freeList = node;
        std::cout << "OrderNodePool: Deallocated node " << node << std::endl;
    }

private:
    OrderNode pool[POOL_SIZE];
    OrderNode *freeList;
};

class OrderBook
    std::vector<std::string> getKnownProducts() const;
    std::vector<Order> getOrders(OrderBookType type, const std::string& product, const std::string& timestamp) const;
    static double getHighPrice(const std::vector<Order>& orders);
    static double getLowPrice(const std::vector<Order>& orders);
{
public:
    OrderBook();
    ~OrderBook();

    // O(1) insert/cancel/best-bid/ask
    void insertOrder(const Order &order);
    bool removeOrder(uint64_t orderId);
    OrderNode *findOrder(uint64_t orderId);
    OrderNode *bestBid() const;
    OrderNode *bestAsk() const;

private:
    static size_t priceToIndex(const double price);
    // Price-indexed array for price levels
    std::array<PriceLevel, PRICE_GRID_SIZE> bidLevels;
    std::array<PriceLevel, PRICE_GRID_SIZE> askLevels;
    // Fast order lookup
    std::unordered_map<uint64_t, OrderNode *> orderLookup;
    // Object pool for OrderNode
    OrderNodePool nodePool;
};