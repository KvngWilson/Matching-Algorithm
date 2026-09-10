#include <vector>
#include <iostream>
#include <algorithm>
#include "HybridPolicy.h"

struct HybridAllocation : public AllocationStrategy {
    HybridPolicyConfig config;
    HybridAllocation(HybridPolicyConfig cfg) : config(cfg) {}
    void allocate(std::vector<OrderNode*>& nodes, uint64_t incomingQty, std::vector<uint64_t>& fills) override {
        uint64_t fifoQty = std::max(static_cast<uint64_t>(incomingQty * config.fifoPercent), config.minFifoQty);
        fifoQty = std::min(fifoQty, incomingQty);
        uint64_t remainingQty = incomingQty - fifoQty;
        // FIFO stage
        uint64_t fifoLeft = fifoQty;
        for (size_t i = 0; i < nodes.size() && fifoLeft > 0; ++i) {
            uint64_t avail = static_cast<uint64_t>(nodes[i]->order.amount);
            uint64_t fill = std::min(avail, fifoLeft);
            fills[i] = fill;
            fifoLeft -= fill;
        }
        // Pro-rata stage
        if (remainingQty == 0) return;
        uint64_t totalEntitlement = 0;
        for (auto* node : nodes) {
            totalEntitlement += static_cast<uint64_t>(node->order.amount);
        }
        if (totalEntitlement == 0) return;
        std::vector<uint64_t> allocated(nodes.size(), 0);
        std::vector<uint64_t> remainder(nodes.size(), 0);
        uint64_t allocatedSum = 0;
        for (size_t i = 0; i < nodes.size(); ++i) {
            uint64_t raw = static_cast<uint64_t>(nodes[i]->order.amount) * remainingQty;
            allocated[i] = raw / totalEntitlement;
            remainder[i] = raw % totalEntitlement;
            allocatedSum += allocated[i];
        }
        uint64_t residual = remainingQty - allocatedSum;
        std::vector<size_t> idx(nodes.size());
        for (size_t i = 0; i < nodes.size(); ++i) idx[i] = i;
        std::sort(idx.begin(), idx.end(), [&](size_t a, size_t b) { return remainder[a] > remainder[b]; });
        for (size_t i = 0; i < nodes.size() && residual > 0; ++i, --residual) {
            allocated[idx[i]] += 1;
        }
        for (size_t i = 0; i < nodes.size(); ++i) {
            fills[i] += allocated[i];
        }
    }
};

void HybridPolicy::match(OrderBook& book, const Event& incoming) {
    HybridAllocation strategy(config);
    match_at_price_level(book, incoming, strategy);
}