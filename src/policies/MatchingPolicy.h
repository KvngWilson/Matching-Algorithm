#pragma once
#include "MatchingUtils.h"
class MatchingPolicy {
public:
    virtual ~MatchingPolicy() = default;
    virtual MatchResult match(OrderBook& book, const Event& incoming) = 0;
};
