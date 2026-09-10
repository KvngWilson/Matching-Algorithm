#include "MarketDataAggregator.h"

MarketDataAggregator::MarketDataAggregator() {}
MarketDataAggregator::~MarketDataAggregator() {}

double MarketDataAggregator::get24HHigh(const std::string &product, const std::string &currentTimestamp)
{
    auto recentOrders = getOrdersInLast24H(product, currentTimestamp);
    if (recentOrders.empty())
        return 0;
    double maxPrice = recentOrders[0].price;
    for (const Order &o : recentOrders)
        if (o.price > maxPrice)
            maxPrice = o.price;
    return maxPrice;
}

double MarketDataAggregator::get24HLow(const std::string &product, const std::string &currentTimestamp)
{
    auto recentOrders = getOrdersInLast24H(product, currentTimestamp);
    if (recentOrders.empty())
        return 0;
    double minPrice = recentOrders[0].price;
    for (const Order &o : recentOrders)
        if (o.price < minPrice)
            minPrice = o.price;
    return minPrice;
}

double MarketDataAggregator::get24HVolume(const std::string &product, const std::string &currentTimestamp)
{
    auto recentOrders = getOrdersInLast24H(product, currentTimestamp);
    double totalVolume = 0;
    for (const Order &o : recentOrders)
        totalVolume += o.amount;
    return totalVolume;
}

std::vector<Order> MarketDataAggregator::getOrdersInLast24H(const std::string &product, const std::string &currentTimestamp)
{
    std::vector<Order> result;
    auto it = productOrders.find(product);
    if (it != productOrders.end()) {
        for (const Order &o : it->second) {
            // TODO: filter by timestamp if needed
            result.push_back(o);
        }
    }
    return result;
}
