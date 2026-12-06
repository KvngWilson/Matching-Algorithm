#include "SnapshotManager.h"
#include "RecordCodec.h"
#include <filesystem>
#include <fstream>
SnapshotManager::SnapshotManager(const std::string& filename):snapshotFilename(filename) {}
SnapshotManager::~SnapshotManager() = default;
void SnapshotManager::saveSnapshot(const OrderBook& book) {
    auto tmp=snapshotFilename+".tmp";
    try {
        std::ofstream out(tmp,std::ios::trunc|std::ios::binary); RecordCodec::checkField(book.instrument());
        out<<"S1 "<<std::quoted(book.instrument())<<' '<<book.size()<<'\n';
        for(const auto& o:book.orders()) RecordCodec::write(out,{EventType::NewOrder,o.id,o.price,o.amount,o.product,o.timestamp,o.type,o.username});
        out.close(); if(!out) throw std::runtime_error("snapshot write failed");
        std::filesystem::rename(tmp,snapshotFilename);
    } catch(...) {std::error_code ec;std::filesystem::remove(tmp,ec);throw;}
}
bool SnapshotManager::loadSnapshot(OrderBook& book) {
    std::ifstream in(snapshotFilename,std::ios::binary); if(!in) return false;
    try {
        std::string line,version; if(!std::getline(in,line)||in.eof()) return false;
        std::istringstream header(line); header>>version; if(version!="S1") return false;
        auto product=RecordCodec::field(header); auto count=RecordCodec::number(header); RecordCodec::end(header);
        if(count>OrderNodePool::POOL_SIZE || (count && product.empty()) || (!book.instrument().empty() && book.instrument()!=product)) return false;
        OrderBook staged(product);
        for(uint64_t i=0;i<count;++i) {
            if(!std::getline(in,line)||in.eof()) return false;
            auto e=RecordCodec::read(line); if(e.type!=EventType::NewOrder || !staged.insertOrder(e.asOrder())) return false;
        }
        if(std::getline(in,line)||in.bad()) return false;
        if(staged.bestBid() && staged.bestAsk() && staged.bestBid()->order.price>=staged.bestAsk()->order.price) return false;
        book.swap(staged); return true;
    } catch(const std::runtime_error&) { return false; }
}
