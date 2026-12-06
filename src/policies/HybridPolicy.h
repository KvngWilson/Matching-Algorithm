#pragma once
#include "MatchingPolicy.h"
struct HybridPolicyConfig {
    uint32_t fifoBasisPoints{5000}; // 0..10000
    Quantity minFifoQty{1};
};
struct HybridPolicy : MatchingPolicy {
    explicit HybridPolicy(HybridPolicyConfig cfg = {});
    MatchResult match(OrderBook& book,const Event& incoming) override;
private:
    HybridPolicyConfig config;
};
