#pragma once
#include "OrderBook.h"
#include "Event.h"
#include <algorithm>
#include <stdexcept>
#include <vector>
struct Trade { uint64_t makerId, takerId; Price price; Quantity quantity; };
struct MatchResult {
    Quantity filledQty{};
    Quantity remainingQty{};
    std::vector<Trade> trades;
    bool accepted{false};
};
namespace MatchingUtils {
inline void fifo(const std::vector<OrderNode*>& nodes, Quantity qty, std::vector<Quantity>& fills) {
    for(size_t i=0;i<nodes.size() && qty;++i) {
        auto fill=std::min(qty,nodes[i]->order.amount-fills[i]); fills[i]+=fill; qty-=fill;
    }
}
inline void proRata(const std::vector<OrderNode*>& nodes, Quantity qty, std::vector<Quantity>& fills) {
    WideQuantity total=0; for(size_t i=0;i<nodes.size();++i) total+=nodes[i]->order.amount-fills[i];
    qty=static_cast<Quantity>(std::min<WideQuantity>(qty,total)); if(!qty) return;
    struct Remainder { size_t index; WideQuantity value; };
    std::vector<Remainder> residuals; residuals.reserve(nodes.size());
    Quantity left=qty;
    for(size_t i=0;i<nodes.size();++i) {
        auto available=nodes[i]->order.amount-fills[i];
        if(!available) continue;
        auto raw=static_cast<unsigned __int128>(available)*qty;
        auto fill=static_cast<Quantity>(raw/total);
        fills[i]+=fill; left-=fill;
        if(fill<available) residuals.push_back({i,raw%total});
    }
    std::sort(residuals.begin(),residuals.end(),[](auto a,auto b){return a.value!=b.value?a.value>b.value:a.index<b.index;});
    for(auto r:residuals) { if(!left) break; ++fills[r.index]; --left; }
    if(left) throw std::logic_error("unallocated residual");
}
// Validate each price-level allocation before mutating it. Policy only decides allocations.
template<class Allocate>
MatchResult match(OrderBook& book, const Event& incoming, Allocate allocate) {
    MatchResult result{0,incoming.quantity,{},false};
    if(incoming.type!=EventType::NewOrder || !book.accepts(incoming.asOrder())) return result;
    // The single-writer engine traverses best levels in order. A partially filled level ends matching.
    result.accepted=true;
    while(result.remainingQty) {
        auto* head=incoming.side==OrderBookType::bid?book.bestAsk():book.bestBid();
        if(!head || (incoming.side==OrderBookType::bid?incoming.price<head->order.price:incoming.price>head->order.price)) break;
        std::vector<OrderNode*> nodes; WideQuantity total=0;
        for(auto* n=head;n;n=n->next) {nodes.push_back(n); total+=n->order.amount;}
        auto executable=static_cast<Quantity>(std::min<WideQuantity>(total,result.remainingQty));
        std::vector<Quantity> fills(nodes.size(),0); allocate(nodes,executable,fills);
        Quantity sum=0;
        for(size_t i=0;i<nodes.size();++i) {
            if(fills[i]>nodes[i]->order.amount || fills[i]>executable-sum) throw std::logic_error("invalid allocation");
            sum+=fills[i];
        }
        if(sum!=executable) throw std::logic_error("incomplete allocation");
        result.trades.reserve(result.trades.size()+nodes.size());
        for(size_t i=0;i<nodes.size();++i) if(fills[i]) {
            auto id=nodes[i]->order.id;
            result.trades.push_back({id,incoming.orderId,nodes[i]->order.price,fills[i]});
            book.reduceOrder(id,fills[i]);
        }
        result.filledQty+=sum; result.remainingQty-=sum;
    }
    return result;
}
}
