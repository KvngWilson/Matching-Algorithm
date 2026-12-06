#pragma once
#include "MatchingPolicy.h"
struct ProRataPolicy : MatchingPolicy {
    MatchResult match(OrderBook& book, const Event& incoming) override;
};
