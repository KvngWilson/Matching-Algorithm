// ProRataPolicy.h
// Implements pro-rata allocation matching policy
#pragma once

#include "OrderBook.h"
#include "Event.h"

struct ProRataPolicy
{
    void match(OrderBook &book, const Event &incoming);
};
