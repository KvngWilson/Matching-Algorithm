#include "OrderIntake.h"
#include <stdexcept>
bool OrderIntake::validateOrder(const Event& e) const {
    if(!e.orderId || e.product.empty()) return false;
    if(e.type==EventType::CancelOrder) return !e.price && !e.quantity;
    return e.type==EventType::NewOrder && e.price && e.quantity && e.quantity<=MAX_ORDER_QUANTITY && validSide(e.side);
}
void OrderIntake::normalizeOrder(Event&) const { /* Already normalized by decimal boundary. */ }
void OrderIntake::enqueueOrder(const Event& e) {
    if(!validateOrder(e)) throw std::invalid_argument("invalid command");
    std::lock_guard<std::mutex> lock(mutex_);
    if(queue_.size()>=65536) throw std::overflow_error("intake queue full");
    queue_.push_back(e);
}
bool OrderIntake::getNextOrder(Event& e) {
    std::lock_guard<std::mutex> lock(mutex_); if(queue_.empty()) return false;
    e=queue_.front(); queue_.pop_front(); return true;
}
