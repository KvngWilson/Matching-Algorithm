#include "MatchingEngine.h"
#include "PriceTimePolicy.h"
#include "ProRataPolicy.h"
#include "HybridPolicy.h"
#include <cassert>
#include <random>
#include <map>
#include <iostream>
template<class Policy> void exercise() {
    OrderBook b("X");MatchingEngineCore<Policy> e(b);std::mt19937 rng(12345);
    std::map<uint64_t,Quantity> active;
    for(uint64_t id=1;id<=20000;++id) {
        if(id%5==0 && !active.empty()) {
            auto target=active.begin()->first;
            assert(e.processEvent({EventType::CancelOrder,target,0,0,"X",""}).accepted);active.erase(target);
        } else {
            Event c{EventType::NewOrder,id,100+rng()%10,1+rng()%100,"X","",rng()%2?OrderBookType::bid:OrderBookType::ask};
            auto r=e.processEvent(c);assert(r.accepted && r.filledQty+r.remainingQty==c.quantity);
            Quantity sum=0;for(auto t:r.trades) {
                assert(t.takerId==id && t.quantity && active.count(t.makerId) && active.at(t.makerId)>=t.quantity);
                assert(c.side==OrderBookType::bid?t.price<=c.price:t.price>=c.price);
                sum+=t.quantity;auto& q=active.at(t.makerId);q-=t.quantity;if(!q)active.erase(t.makerId);
            }
            assert(sum==r.filledQty);if(r.remainingQty)active[id]=r.remainingQty;
        }
        assert(b.size()==active.size());
        assert(!b.bestBid()||!b.bestAsk()||b.bestBid()->order.price<b.bestAsk()->order.price);
        if(id%100==0 || id==20000) for(auto& o:b.orders()) assert(active.at(o.id)==o.amount);
    }
}
int main(){exercise<PriceTimePolicy>();exercise<ProRataPolicy>();exercise<HybridPolicy>();std::cout<<"60000 deterministic commands checked\n";}
