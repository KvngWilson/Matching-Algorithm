#pragma once
#include "MatchingUtils.h"
#include <utility>
// Single-writer, synchronous command processor. Exceptions are fatal to the session.
template<class MatchingPolicy>
class MatchingEngineCore {
public:
    explicit MatchingEngineCore(OrderBook& book, MatchingPolicy policy = MatchingPolicy{}) : book_(book), policy_(std::move(policy)) {}
    MatchResult processEvent(const Event& evt) {
        if(failed_) throw std::logic_error("matching session failed; reconstruct book");
        MatchResult rejected{0,evt.quantity,{},false};
        if(evt.type==EventType::CancelOrder) {
            if(!evt.orderId || evt.price || evt.quantity || evt.product!=book_.instrument()) return rejected;
            return {0,0,{},book_.removeOrder(evt.orderId)};
        }
        if(evt.type!=EventType::NewOrder || !book_.accepts(evt.asOrder())) return rejected;
        // Conservative capacity admission: reject even marketable orders at full capacity.
        if(book_.size()==OrderNodePool::POOL_SIZE) return rejected;
        try {
        auto result=policy_.match(book_,evt);
        if(result.accepted && result.remainingQty) {
            auto order=evt.asOrder(); order.amount=result.remainingQty;
            if(!book_.insertOrder(order)) throw std::logic_error("remainder insertion failed");
        }
        return result;
        } catch (...) { failed_=true; throw; }
    }
private:
    OrderBook& book_;
    MatchingPolicy policy_;
    bool failed_{false};
};
