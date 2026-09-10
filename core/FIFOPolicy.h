// FIFOPolicy.h
#pragma once
#include "IMatchingPolicy.h"

class FIFOPolicy : public IMatchingPolicy {
public:
    void match(IOrderBook& book, const Event& evt) override {
        // FIFO matching logic
        book.addOrder(OrderBookEntry{/*...populate from evt...*/});
    }
};
