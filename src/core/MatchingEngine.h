#include <cstdint>
#ifndef MATCH_RESULT_STUB
#define MATCH_RESULT_STUB
struct MatchResult {
    uint64_t filledQty = 0;
};
#endif
// MatchingEngine.h
// Template-based, zero-virtual matching engine core

#pragma once

#include "OrderBook.h"
#include "Event.h"
#include "../services/MarketDataPublisher.h"
#include "AsyncPersistence.h"


// MatchingEngine.h
// Template-based, zero-virtual matching engine core

#pragma once

#include "OrderBook.h"
#include "Event.h"
#include "../services/MarketDataPublisher.h"
#include "AsyncPersistence.h"

// Modern explicit template version
template <typename MatchingPolicy>
class MatchingEngineCore {
public:
    MatchingEngineCore(OrderBook& book)
        : orderBook(book) {}

    void processEvent(const Event& evt)
    {
        switch (evt.type)
        {
            case EventType::NewOrder:
                handleNewOrder(evt);
                break;

            case EventType::CancelOrder:
                orderBook.removeOrder(evt.orderId);
                break;

            case EventType::ModifyOrder:
                // TODO: implement modify logic
                break;
        }
    }

private:
    OrderBook& orderBook;
    MatchingPolicy policy;

    void handleNewOrder(const Event& evt)
    {
        Event incoming = evt;

        // ---- MATCH ----
        auto result = policy.match(orderBook, incoming);

        uint64_t remaining = incoming.quantity - result.filledQty;

        // ---- INSERT REMAINDER ----
        if (remaining > 0)
        {
            Order order(
                incoming.orderId,
                incoming.price,
                remaining,
                incoming.timestamp,
                incoming.product,
                incoming.type
            );

            orderBook.insertOrder(order);
        }

        // ---- ASYNC SIDE EFFECTS (NOT HOT PATH) ----
        enqueuePostTrade(evt, result);
    }

    void enqueuePostTrade(const Event& evt, const MatchResult& result)
    {
        // push to queue for:
        // - wallet updates
        // - persistence
        // - market data
    }
};