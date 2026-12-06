#include "MatchingEngine.h"
#include "PriceTimePolicy.h"
#include <cassert>
#include <limits>
Event order(uint64_t id, Price p, Quantity q, OrderBookType side=OrderBookType::ask,std::string product="BTCUSD") {
    return {EventType::NewOrder,id,p,q,product,"time",side};
}
int main() {
    OrderBook book("BTCUSD"); MatchingEngineCore<PriceTimePolicy> engine(book);
    assert(engine.processEvent(order(1,100,30)).accepted);
    assert(engine.processEvent(order(2,101,40)).accepted);
    assert(engine.processEvent(order(3,102,50)).accepted);
    assert(engine.processEvent(order(4,102,60)).accepted);
    assert(!engine.processEvent(order(1,102,1,OrderBookType::bid)).accepted);
    assert(!engine.processEvent(order(5,102,1,OrderBookType::bid,"OTHER")).accepted);
    assert(!engine.processEvent(order(5,0,1)).accepted);
    assert(!engine.processEvent(order(5,100,0)).accepted);
    assert(!engine.processEvent(order(5,100,1,OrderBookType::unknown)).accepted);
    auto r=engine.processEvent(order(5,102,100,OrderBookType::bid));
    assert(r.accepted && r.filledQty==100 && r.remainingQty==0 && r.trades.size()==3);
    assert(r.trades[0].makerId==1 && r.trades[0].price==100 && r.trades[0].quantity==30);
    assert(r.trades[1].makerId==2 && r.trades[1].price==101 && r.trades[1].quantity==40);
    assert(r.trades[2].makerId==3 && r.trades[2].price==102 && r.trades[2].quantity==30);
    assert(book.bestAsk()->order.id==3 && book.bestAsk()->order.amount==20);
    assert(book.size()==2 && !book.bestBid());
    assert(!engine.processEvent({EventType::CancelOrder,3,0,0,"OTHER",""}).accepted);
    assert(engine.processEvent({EventType::CancelOrder,3,0,0,"BTCUSD",""}).accepted);
    assert(!engine.processEvent({EventType::CancelOrder,3,0,0,"BTCUSD",""}).accepted);
    assert(book.bestAsk()->order.id==4);
    auto rest=engine.processEvent(order(6,103,70,OrderBookType::bid));
    assert(rest.filledQty==60 && rest.remainingQty==10 && book.bestBid()->order.id==6);
    assert(book.bestBid()->order.price==103 && !book.bestAsk());
    auto sell=engine.processEvent(order(7,100,5));
    assert(sell.trades[0].price==103 && sell.filledQty==5 && book.bestBid()->order.amount==5);
    assert(!engine.processEvent({EventType::ModifyOrder,6,101,1,"BTCUSD","",OrderBookType::bid}).accepted);
    assert(book.getOrders(OrderBookType::bid,"BTCUSD","wrong").empty());
    assert(book.getOrders(OrderBookType::bid,"BTCUSD","time").size()==1);
    assert(parseUnits("0.02187308")==2187308 && parseUnits("0.75")==75000000);
    assert(parseUnits(formatUnits(UINT64_MAX))==UINT64_MAX);
    for(auto text:{"NaN","-1","1.000000001","1e3","184467440737.09551616","."}) {
        bool threw=false;try{(void)parseUnits(text);}catch(const std::exception&){threw=true;}assert(threw);
    }
    OrderBook full("X"); MatchingEngineCore<PriceTimePolicy> fullEngine(full);
    for(size_t i=1;i<=OrderNodePool::POOL_SIZE;++i) assert(fullEngine.processEvent(order(i,1,1,OrderBookType::bid,"X")).accepted);
    assert(!fullEngine.processEvent(order(999999,1,1,OrderBookType::ask,"X")).accepted);
    assert(full.removeOrder(1)); assert(fullEngine.processEvent(order(999999,1,1,OrderBookType::bid,"X")).accepted);
}
