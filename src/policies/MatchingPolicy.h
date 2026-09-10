// MatchingPolicy.h
// Abstract base and concrete matching policies for allocation

#pragma once

#include "OrderBook.h"
#include "Event.h"


class MatchingPolicy {
public:
    /**
     * @brief Abstract base class for matching policies. Defines interface for matching logic.
     */
    virtual ~MatchingPolicy() = default;
    /**
     * @brief Matches incoming order against the order book.
     */
    virtual void match(OrderBook& book, const Event& incoming) = 0;
};
