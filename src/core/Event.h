// Event.h
// Defines the Event type for order intake and matching engine

#pragma once
#include <string>
#include <cstdint>

enum class EventType
{
    NewOrder,
    CancelOrder,
    ModifyOrder,
    Trade,
    BookUpdate
};

struct Event
{
    EventType type;
    uint64_t orderId;
    uint32_t price;
    uint32_t quantity;
    std::string product;
    std::string timestamp;
};
