#include <vector>
#include <algorithm>
#include <cstdint>

// AllocationStrategy interface
struct AllocationStrategy {
    virtual void allocate(std::vector<OrderNode*>& nodes, uint64_t incomingQty, std::vector<uint64_t>& fills) = 0;
    virtual ~AllocationStrategy() = default;
};

// Shared matching loop
inline void match_at_price_level(OrderBook& book, const Event& incoming, AllocationStrategy& strategy) {
    std::vector<OrderNode*> nodes;
    OrderNode* node = (incoming.type == OrderBookType::bid) ? book.bestAsk() : book.bestBid();
    while (node && node->order.price == incoming.price && node->order.amount > 0) {
        nodes.push_back(node);
        node = node->next;
    }
    std::vector<uint64_t> fills(nodes.size(), 0);
    strategy.allocate(nodes, incoming.quantity, fills);
    // Apply fills and mark for removal
    std::vector<uint64_t> removeIds;
    for (size_t i = 0; i < nodes.size(); ++i) {
        uint64_t fill = std::min(fills[i], static_cast<uint64_t>(nodes[i]->order.amount));
        nodes[i]->order.amount -= fill;
        std::cout << "match_at_price_level: node=" << nodes[i] << " order.id=" << nodes[i]->order.id << " fill=" << fill << " remaining=" << nodes[i]->order.amount << std::endl;
        if (nodes[i]->order.amount == 0) {
            removeIds.push_back(nodes[i]->order.id);
        }
    }
    // Remove after iteration to avoid pointer invalidation
    for (uint64_t id : removeIds) {
        std::cout << "match_at_price_level: Removing order id=" << id << std::endl;
        book.removeOrder(id);
    }
}
#pragma once

#include "OrderBook.h"
#include "Event.h"

namespace MatchingUtils
{
    inline size_t collectPriceLevel(
        OrderBook &book,
        const Event &incoming,
        OrderNode **outNodes,
        size_t maxNodes)
    {
        size_t count = 0;
        OrderNode *node = (incoming.type == OrderBookType::bid)
                              ? book.bestAsk()
                              : book.bestBid();
        if (!node || node->order.price != incoming.price)
            return 0;
        while (node &&
               node->order.price == incoming.price &&
               node->order.amount > 0 &&
               count < maxNodes)
        {
            outNodes[count] = node;
            std::cout << "collectPriceLevel: node=" << node << " order.id=" << node->order.id << " price=" << node->order.price << std::endl;
            ++count;
            node = node->next;
        }
        if (count >= maxNodes) {
            std::cout << "collectPriceLevel: maxNodes limit reached: " << maxNodes << std::endl;
        }
        return count;
    }
}