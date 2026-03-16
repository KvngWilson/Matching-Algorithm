#include <algorithm>
#include "OrderBook.h"
#include "CSVReader.h"
#include <map>
#include <ctime>

// Helper function to parse timestamp string to time_t
static time_t parseTimestamp(const std::string &timestamp)
{
    std::tm tm = {};
    const char *result = strptime(timestamp.c_str(), "%Y-%m-%d %H:%M:%S", &tm);

    if (result != nullptr && *result == '\0')
    {
        return mktime(&tm);
    }
    return 0;
}

OrderBook::OrderBook(std::string filename)
{
    orders = CSVReader::readCSV(filename);
}

std::string OrderBook::getNextTime(const std::string &timestamp)
{
    std::string next_timestamp = "";
    for (const OrderBookEntry &e : orders)
    {
        if (e.timestamp > timestamp)
        {
            next_timestamp = e.timestamp;
        }
    }
    if (next_timestamp == "")
    {
        next_timestamp = getEarliestTime();
    }
    return next_timestamp;
}

vector<std::string> OrderBook::getKnownProducts()
{
    std::map<std::string, bool> prodMap;
    for (const OrderBookEntry &e : orders)
    {
        prodMap[e.product] = true;
    }

    std::vector<std::string> products;
    for (const auto &e : prodMap)
    {
        products.push_back(e.first);
    }
    return products;
};

std::vector<OrderBookEntry> OrderBook::getOrders(OrderBookType type, std::string products, std::string timestamp)
{
    std::vector<OrderBookEntry> entries;
    for (const OrderBookEntry &e : orders)
    {
        if (e.orderType == type && e.product == products && e.timestamp == timestamp)
        {
            entries.push_back(e);
        }
    }
    return entries;
};

double OrderBook::getHighPrice(std::vector<OrderBookEntry> &orders)
{
    double max = orders[0].price;
    for (const OrderBookEntry &e : orders)
    {
        if (e.price > max)
        {
            max = e.price;
        }
    };
    return max;
}

double OrderBook::getLowPrice(std::vector<OrderBookEntry> &orders)
{
    double min = orders[0].price;
    for (const OrderBookEntry &e : orders)
    {
        if (e.price < min)
        {
            min = e.price;
        }
    }
    return min;
}

double OrderBook::get24HHigh(const std::string &product, const std::string &currentTimestamp)
{
    std::vector<OrderBookEntry> recentOrders = getOrdersInLast24H(product, currentTimestamp);
    if (recentOrders.empty())
        return 0;
    double maxPrice = recentOrders[0].price;
    for (const OrderBookEntry &e : recentOrders)
    {
        if (e.price > maxPrice)
        {
            maxPrice = e.price;
        }
    }
    return maxPrice;
}

double OrderBook::get24HLow(const std::string &product, const std::string &currentTimestamp)
{
    std::vector<OrderBookEntry> recentOrders = getOrdersInLast24H(product, currentTimestamp);
    if (recentOrders.empty())
        return 0;
    double minPrice = recentOrders[0].price;
    for (const OrderBookEntry &e : recentOrders)
    {
        if (e.price < minPrice)
        {
            minPrice = e.price;
        }
    }
    return minPrice;
}

double OrderBook::get24HVolume(const std::string &product, const std::string &currentTimestamp)
{
    std::vector<OrderBookEntry> recentOrders = getOrdersInLast24H(product, currentTimestamp);
    double totalVolume = 0;
    for (const OrderBookEntry &e : recentOrders)
    {
        totalVolume += e.amount;
    }
    return totalVolume;
}

std::vector<OrderBookEntry> OrderBook::getOrdersInLast24H(const std::string &product, const std::string &currentTimestamp)
{
    std::vector<OrderBookEntry> result;
    time_t now = parseTimestamp(currentTimestamp);
    if (now == 0)
        return result;
    time_t windowStart = now - 24 * 60 * 60;
    for (const OrderBookEntry &e : orders)
    {
        if (e.product == product)
        {
            time_t orderTime = parseTimestamp(e.timestamp);
            if (orderTime >= windowStart && orderTime <= now)
            {
                result.push_back(e);
            }
        }
    }
    return result;
}

void OrderBook::insertOrder(const OrderBookEntry &order)
{
    orders.push_back(order);
    std::sort(orders.begin(), orders.end(), OrderBookEntry::compareByTimestamp);
}

std::vector<OrderBookEntry> OrderBook::matchAsksToBids(std::string product, std::string timestamp)
{
    std::vector<OrderBookEntry> sales;
    // Get asks and bids for this product and timestamp
    std::vector<OrderBookEntry> asks;
    std::vector<OrderBookEntry> bids;
    for (OrderBookEntry e : orders)
    {
        if (e.product == product && e.timestamp == timestamp)
        {
            if (e.orderType == OrderBookType::offer)
            {
                asks.push_back(e);
            }
            else if (e.orderType == OrderBookType::bid)
            {
                bids.push_back(e);
            }
        }
    }
    // Sort asks lowest first
    std::sort(asks.begin(), asks.end(), OrderBookEntry::compareByPriceAsc);
    // Sort bids highest first
    std::sort(bids.begin(), bids.end(), OrderBookEntry::compareByPriceDesc);

    for (auto &ask : asks)
    {
        for (auto &bid : bids)
        {
            if (bid.price >= ask.price && bid.amount > 0 && ask.amount > 0)
            {
                OrderBookEntry sale(
                    ask.price,
                    0.0,
                    timestamp,
                    product,
                    OrderBookType::sale);
                // Case 1: bid.amount == ask.amount
                if (bid.amount == ask.amount)
                {
                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount = 0;
                    ask.amount = 0;
                    break;
                }
                // Case 2: bid.amount > ask.amount
                else if (bid.amount > ask.amount)
                {
                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount -= ask.amount;
                    ask.amount = 0;
                    break;
                }
                // Case 3: bid.amount < ask.amount
                else if (bid.amount < ask.amount)
                {
                    sale.amount = bid.amount;
                    sales.push_back(sale);
                    ask.amount -= bid.amount;
                    bid.amount = 0;
                }
            }
        }
    }
    return sales;
}

std::string OrderBook::getEarliestTime()
{
    if (orders.empty())
        return "";
    std::string earliest = orders[0].timestamp;
    for (const OrderBookEntry &e : orders)
    {
        if (e.timestamp < earliest)
        {
            earliest = e.timestamp;
        }
    }
    return earliest;
}