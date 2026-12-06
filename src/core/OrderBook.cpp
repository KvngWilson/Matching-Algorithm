#include "OrderBook.h"
#include <algorithm>
#include <utility>
OrderNodePool::OrderNodePool() : pool(new OrderNode[POOL_SIZE]), freeList(pool.get()) {
    for (size_t i=0; i+1<POOL_SIZE; ++i) pool[i].next=&pool[i+1];
}
OrderNode* OrderNodePool::allocate() {
    if (!freeList) return nullptr;
    auto* n=freeList; freeList=n->next; n->next=n->prev=nullptr; return n;
}
void OrderNodePool::deallocate(OrderNode* n) noexcept { n->prev=nullptr; n->next=freeList; freeList=n; }
OrderBook::OrderBook(std::string product) : product_(std::move(product)), nodePool(new OrderNodePool) {
    orderLookup.reserve(OrderNodePool::POOL_SIZE);
}
bool OrderBook::accepts(const Order& o) const {
    return o.id && o.price && o.amount && o.amount <= MAX_ORDER_QUANTITY && validSide(o.type)
        && !o.product.empty() && (product_.empty() || product_==o.product) && !findOrder(o.id);
}
bool OrderBook::insertOrder(const Order& o) {
    if (!accepts(o) || size() == OrderNodePool::POOL_SIZE) return false;
    auto& levels=o.type==OrderBookType::bid?bidLevels:askLevels;
    auto* n=nodePool->allocate();
    if (!n) return false;
    bool indexed=false;
    try {
        n->order=o;
        if (product_.empty()) product_=o.product;
        orderLookup.emplace(o.id,n); indexed=true;
        auto& l=levels[o.price];
        n->prev=l.tail;
        if(l.tail) l.tail->next=n; else l.head=n;
        l.tail=n; l.total+=o.amount;
    } catch (...) {
        if(indexed) orderLookup.erase(o.id);
        nodePool->deallocate(n); throw;
    }
    return true;
}
bool OrderBook::removeOrder(uint64_t id) {
    auto it=orderLookup.find(id); if(it==orderLookup.end()) return false;
    auto* n=it->second;
    auto& levels=n->order.type==OrderBookType::bid?bidLevels:askLevels;
    auto level=levels.find(n->order.price); auto& l=level->second;
    if(n->prev) n->prev->next=n->next; else l.head=n->next;
    if(n->next) n->next->prev=n->prev; else l.tail=n->prev;
    l.total-=n->order.amount;
    if(!l.head) levels.erase(level);
    orderLookup.erase(it); nodePool->deallocate(n); return true;
}
bool OrderBook::reduceOrder(uint64_t id, Quantity fill) {
    auto* n=findOrder(id); if(!n || !fill || fill>n->order.amount) return false;
    if(fill==n->order.amount) return removeOrder(id);
    auto& levels=n->order.type==OrderBookType::bid?bidLevels:askLevels;
    levels.at(n->order.price).total-=fill; n->order.amount-=fill; return true;
}
OrderNode* OrderBook::findOrder(uint64_t id) const { auto it=orderLookup.find(id); return it==orderLookup.end()?nullptr:it->second; }
OrderNode* OrderBook::bestBid() const { return bidLevels.empty()?nullptr:bidLevels.rbegin()->second.head; }
OrderNode* OrderBook::bestAsk() const { return askLevels.empty()?nullptr:askLevels.begin()->second.head; }
std::vector<Order> OrderBook::orders() const {
    std::vector<Order> result; result.reserve(size());
    for(const auto* levels : {&bidLevels,&askLevels})
        for(const auto& entry : *levels) for(auto* n=entry.second.head;n;n=n->next) result.push_back(n->order);
    return result;
}
std::vector<std::string> OrderBook::getKnownProducts() const { return product_.empty()?std::vector<std::string>{}:std::vector<std::string>{product_}; }
std::vector<Order> OrderBook::getOrders(OrderBookType type,const std::string& product,const std::string& timestamp) const {
    auto result=orders(); result.erase(std::remove_if(result.begin(),result.end(),[&](const Order& o){return o.type!=type || o.product!=product || (!timestamp.empty() && o.timestamp!=timestamp);}),result.end()); return result;
}
Price OrderBook::getHighPrice(const std::vector<Order>& v) { Price p=0; for(const auto& o:v) p=std::max(p,o.price); return p; }
Price OrderBook::getLowPrice(const std::vector<Order>& v) { if(v.empty()) return 0; Price p=v.front().price; for(const auto& o:v) p=std::min(p,o.price); return p; }
void OrderBook::swap(OrderBook& o) noexcept { using std::swap; swap(product_,o.product_); bidLevels.swap(o.bidLevels); askLevels.swap(o.askLevels); orderLookup.swap(o.orderLookup); nodePool.swap(o.nodePool); }
