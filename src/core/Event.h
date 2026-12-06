#pragma once
#include "Order.h"
enum class EventType { NewOrder, CancelOrder, ModifyOrder, Trade, BookUpdate };
struct Event {
    EventType type{EventType::NewOrder};
    uint64_t orderId{};
    Price price{};
    Quantity quantity{};
    std::string product;
    std::string timestamp;
    OrderBookType side{OrderBookType::unknown};
    std::string username{"dataset"};
    Order asOrder() const { return {orderId, price, quantity, timestamp, product, side, username}; }
};
