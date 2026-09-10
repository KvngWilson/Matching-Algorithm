// OrderBook.h
#pragma once
#include "IOrderBook.h"
#include <vector>
#include "OrderBookEntry.h"

class OrderBook : public IOrderBook {
public:
    void addOrder(const OrderBookEntry& entry) override {
        // ...add order logic...
    }
    void removeOrder(uint64_t orderId) override {
        // ...remove order logic...
    }
    OrderBookEntry getBestBid() const override {
        // ...return best bid...
        return OrderBookEntry{};
    }
    OrderBookEntry getBestAsk() const override {
        // ...return best ask...
        return OrderBookEntry{};
    }
private:
    std::vector<OrderBookEntry> orders_;
};
