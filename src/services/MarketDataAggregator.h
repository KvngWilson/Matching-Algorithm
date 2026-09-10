// MarketDataAggregator.h
// Aggregates market data and statistics for reporting

#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include "Order.h"

class MarketDataAggregator
{
public:
    MarketDataAggregator();
    ~MarketDataAggregator();

    // Aggregate statistics for a product
    double get24HHigh(const std::string &product, const std::string &currentTimestamp);
    double get24HLow(const std::string &product, const std::string &currentTimestamp);
    double get24HVolume(const std::string &product, const std::string &currentTimestamp);
    std::vector<Order> getOrdersInLast24H(const std::string &product, const std::string &currentTimestamp);

private:
    std::unordered_map<std::string, std::vector<Order>> productOrders;
};