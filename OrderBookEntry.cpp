#include "OrderBookEntry.h"

OrderBookEntry::OrderBookEntry(double _price, double _amount, string _timestamp, string _product, OrderBookType _orderType, std::string _username)
    : price(_price), amount(_amount), timestamp(_timestamp), product(_product), orderType(_orderType), username(_username) {}

OrderBookType OrderBookEntry::stringToOrderBookType(std::string s)
{
    if (s == "bid")
    {
        return OrderBookType::bid;
    }
    if (s == "ask")
    {
        return OrderBookType::offer;
    }

    return OrderBookType::unknown;
}