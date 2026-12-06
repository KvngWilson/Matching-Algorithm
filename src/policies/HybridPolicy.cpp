#include "HybridPolicy.h"
HybridPolicy::HybridPolicy(HybridPolicyConfig cfg):config(cfg) { if(cfg.fifoBasisPoints>10000) throw std::invalid_argument("FIFO basis points exceed 10000"); }
MatchResult HybridPolicy::match(OrderBook& book,const Event& incoming) {
    return MatchingUtils::match(book,incoming,[this](const auto& nodes,Quantity qty,auto& fills){
        auto fifoQty=std::min(qty,std::max(config.minFifoQty,static_cast<Quantity>(static_cast<unsigned __int128>(qty)*config.fifoBasisPoints/10000)));
        MatchingUtils::fifo(nodes,fifoQty,fills); MatchingUtils::proRata(nodes,qty-fifoQty,fills);
    });
}
