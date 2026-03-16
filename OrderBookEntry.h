#pragma once

#include <string>
using namespace std;

enum class OrderBookType
{
    bid,
    offer,
    sale,
    unknown,
    asksale,
    bidsale
};

class OrderBookEntry
{
    
    public:
    /* Create a new OrderBookEntry with price set to the sent value */
    OrderBookEntry(double _price, double _amount, string _timestamp, string _product, OrderBookType _orderType, std::string username = "dataset");
    std::string username;
    static OrderBookType stringToOrderBookType(std::string s);
    double price;
    double amount;
    string timestamp;
    string product;
    OrderBookType orderType;
    // Comparison function for sorting by timestamp
    static bool compareByTimestamp(const OrderBookEntry &e1, const OrderBookEntry &e2)
    {
        return e1.timestamp < e2.timestamp;
    }
    // Comparison function for sorting by price ascending
    static bool compareByPriceAsc(const OrderBookEntry &e1, const OrderBookEntry &e2)
    {
        return e1.price < e2.price;
    }
    // Comparison function for sorting by price descending
    static bool compareByPriceDesc(const OrderBookEntry &e1, const OrderBookEntry &e2)
    {
        return e1.price > e2.price;
    }
};
