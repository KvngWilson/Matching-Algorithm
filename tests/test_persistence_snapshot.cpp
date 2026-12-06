#include "PersistenceModule.h"
#include "MatchingEngine.h"
#include "PriceTimePolicy.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main() {
    auto path=std::filesystem::path("test_stability_journal.log");
    std::filesystem::remove(path);std::filesystem::remove(path.string()+".snapshot");
    PersistenceModule pm(path.string()); OrderBook b("X");MatchingEngineCore<PriceTimePolicy> e(b);
    std::vector<Event> commands={{EventType::NewOrder,1,100,20,"X","timestamp with space",OrderBookType::ask,"a,b"},
        {EventType::NewOrder,2,100,20,"X","time",OrderBookType::ask},
        {EventType::NewOrder,3,100,5,"X","time",OrderBookType::bid},
        {EventType::CancelOrder,2,0,0,"X","time"},
        {EventType::NewOrder,4,100,20,"X","time",OrderBookType::ask}};
    for(auto c:commands){pm.appendEvent(c);assert(e.processEvent(c).accepted);}
    auto size=std::filesystem::file_size(path);pm.saveSnapshot(b);assert(std::filesystem::file_size(path)==size);
    OrderBook snapshot; assert(pm.loadSnapshot(snapshot));assert(snapshot.size()==2 && snapshot.bestAsk()->order.id==1);
    assert(snapshot.bestAsk()->order.amount==15 && snapshot.bestAsk()->next->order.id==4);
    auto events=pm.replayJournal();assert(events.size()==commands.size() && events[0].username=="a,b" && events[3].quantity==0);
    OrderBook replay;MatchingEngineCore<PriceTimePolicy> re(replay);for(auto c:events)assert(re.processEvent(c).accepted);
    assert(replay.size()==snapshot.size() && replay.bestAsk()->order.amount==snapshot.bestAsk()->order.amount);
    {std::ofstream out(path.string()+".snapshot",std::ios::app);out<<"corrupt";}
    assert(!pm.loadSnapshot(snapshot) && snapshot.size()==2);
    {std::ofstream out(path,std::ios::app);out<<"E1 0";}
    bool threw=false;try{pm.replayJournal();}catch(const std::runtime_error&){threw=true;}assert(threw);
    threw=false;try{pm.appendEvent(commands[0]);}catch(const std::runtime_error&){threw=true;}assert(threw);
    std::filesystem::remove(path);std::filesystem::remove(path.string()+".snapshot");
}
