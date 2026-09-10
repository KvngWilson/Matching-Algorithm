// HybridPolicy.h
// Implements hybrid matching policy combining price-time and pro-rata
#pragma once

#include "OrderBook.h"
#include "Event.h"

struct HybridPolicyConfig
{
    double fifoPercent = 0.5; // e.g., 50% FIFO, 50% pro-rata
    uint64_t minFifoQty = 1;  // minimum allocation for FIFO stage
};

struct HybridPolicy
{
    HybridPolicy(HybridPolicyConfig cfg = {}) : config(cfg) {}
    void match(OrderBook &book, const Event &incoming);
    HybridPolicyConfig config;
};
