// PriceTimePolicy.h
// Implements price-time priority matching policy
#pragma once
#include "OrderBook.h"
#include "Event.h"

struct PriceTimePolicy
{
    void match(OrderBook &book, const Event &incoming);
};
