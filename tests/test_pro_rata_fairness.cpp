#include "MatchingEngine.h"
#include "ProRataPolicy.h"
#include "HybridPolicy.h"
#include "MatchingPolicyFactory.h"
#include <cassert>
Event order(uint64_t id,Quantity qty,OrderBookType side=OrderBookType::ask) {return {EventType::NewOrder,id,100,qty,"X","",side};}
int main() {
    { OrderBook b; MatchingEngineCore<ProRataPolicy> e(b);
      e.processEvent(order(1,40));e.processEvent(order(2,30));e.processEvent(order(3,30));
      auto r=e.processEvent(order(4,51,OrderBookType::bid));
      assert(r.filledQty==51 && r.trades.size()==3);
      assert(r.trades[0].quantity==21 && r.trades[1].quantity==15 && r.trades[2].quantity==15); }
    { OrderBook b; MatchingEngineCore<ProRataPolicy> e(b);
      e.processEvent(order(1,1));e.processEvent(order(2,1));
      auto r=e.processEvent(order(3,1,OrderBookType::bid));assert(r.trades[0].makerId==1); }
    { OrderBook b; MatchingEngineCore<ProRataPolicy> e(b);
      e.processEvent(order(1,UINT64_MAX));e.processEvent(order(2,UINT64_MAX));
      auto r=e.processEvent(order(3,UINT64_MAX,OrderBookType::bid));
      assert(r.filledQty==UINT64_MAX && r.trades[0].quantity==UINT64_MAX/2+1 && r.trades[1].quantity==UINT64_MAX/2); }
    for(auto bp:{0u,5000u,10000u}) {
      OrderBook b; MatchingEngineCore<HybridPolicy> e(b,HybridPolicy({bp,0}));
      e.processEvent(order(1,20));e.processEvent(order(2,80));
      auto r=e.processEvent(order(3,100,OrderBookType::bid));assert(r.filledQty==100 && !b.size());
    }
    { OrderBook b; MatchingEngineCore<HybridPolicy> e(b,HybridPolicy({5000,0}));
      e.processEvent(order(1,20));e.processEvent(order(2,80));
      auto r=e.processEvent(order(3,60,OrderBookType::bid));
      assert(r.filledQty==60 && r.trades[0].quantity==20 && r.trades[1].quantity==40); }
    bool threw=false;try{HybridPolicy bad({10001,0});}catch(const std::invalid_argument&){threw=true;}assert(threw);
    assert(MatchingPolicyFactory::createPolicy("PriceTime")); assert(MatchingPolicyFactory::createPolicy("ProRata"));
    assert(MatchingPolicyFactory::createPolicy("Hybrid"));assert(!MatchingPolicyFactory::createPolicy("unknown"));
}
