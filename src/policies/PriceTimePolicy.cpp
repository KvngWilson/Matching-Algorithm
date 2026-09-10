struct PriceTimeAllocation : public AllocationStrategy {
    void allocate(std::vector<OrderNode*>& nodes, uint64_t incomingQty, std::vector<uint64_t>& fills) override {
        uint64_t remaining = incomingQty;
        for (size_t i = 0; i < nodes.size() && remaining > 0; ++i) {
            uint64_t avail = static_cast<uint64_t>(nodes[i]->order.amount);
            fills[i] = std::min(avail, remaining);
            remaining -= fills[i];
        }
    }
};

void PriceTimePolicy::match(OrderBook& book, const Event& incoming) {
    PriceTimeAllocation strategy;
    match_at_price_level(book, incoming, strategy);
}