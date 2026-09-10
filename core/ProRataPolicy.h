// ProRataPolicy.h
#pragma once
#include "IMatchingPolicy.h"

class ProRataPolicy : public IMatchingPolicy {
public:
    void match(IOrderBook& book, const Event& evt) override {
        // Pro-rata matching logic
        book.addOrder(OrderBookEntry{/*...populate from evt...*/});
    }
};
