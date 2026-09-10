// MatchingEngineCore.h
#pragma once
#include "IOrderBook.h"
#include "IMatchingPolicy.h"
#include "Event.h"

class MatchingEngineCore : public IMatchingEngineCore {
public:
    MatchingEngineCore(IOrderBook& book, IMatchingPolicy& policy)
        : book_(book), policy_(policy) {}

    void processEvent(const Event& evt) override {
        // Pure function-like: (state, event) -> new_state + outputs
        policy_.match(book_, evt);
        // No direct calls to wallet, persistence, UI
    }
private:
    IOrderBook& book_;
    IMatchingPolicy& policy_;
};
