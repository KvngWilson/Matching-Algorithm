#include "MerkelMain.h"
#include "CSVReader.h"
#include "MatchingEngine.h"
#include "PriceTimePolicy.h"
#include "ProRataPolicy.h"
#include "HybridPolicy.h"
#include <iostream>
#include <map>
#include <stdexcept>
namespace {
template<class Policy> void replay(const std::vector<Order>& orders) {
    std::map<std::string,std::unique_ptr<OrderBook>> books;
    uint64_t trades=0,accepted=0, rejected=0;
    for(const auto& o:orders) {
        auto& book=books[o.product]; if(!book) book=std::make_unique<OrderBook>(o.product);
        MatchingEngineCore<Policy> engine(*book,Policy{});
        auto r=engine.processEvent({EventType::NewOrder,o.id,o.price,o.amount,o.product,o.timestamp,o.type,o.username});
        if(r.accepted) {++accepted; trades+=r.trades.size();} else ++rejected;
    }
    std::cout<<"Accepted: "<<accepted<<" Rejected: "<<rejected<<" Trades: "<<trades<<'\n';
    for(const auto& entry:books) {
        const auto& b=*entry.second; std::cout<<entry.first<<" active="<<b.size();
        if(auto* n=b.bestBid()) std::cout<<" bid="<<formatUnits(n->order.price);
        if(auto* n=b.bestAsk()) std::cout<<" ask="<<formatUnits(n->order.price);
        std::cout<<'\n';
    }
    if(rejected) throw std::runtime_error("replay rejected orders");
}
}
void MerkelMain::init(const std::string& filename,const std::string& policy) {
    auto orders=CSVReader::readCSV(filename);
    if(policy=="PriceTime") replay<PriceTimePolicy>(orders);
    else if(policy=="ProRata") replay<ProRataPolicy>(orders);
    else if(policy=="Hybrid") replay<HybridPolicy>(orders);
    else throw std::invalid_argument("unknown policy");
}
