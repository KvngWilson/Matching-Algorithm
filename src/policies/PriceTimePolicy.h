#pragma once
#include "MatchingPolicy.h"
struct PriceTimePolicy : MatchingPolicy {
    MatchResult match(OrderBook& book, const Event& incoming) override;
};
