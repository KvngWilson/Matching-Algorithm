#pragma once

#include "OrderBookEntry.h"
#include "CSVReader.h"
#include <string>
#include <vector>

class OrderBook
{
public:
    OrderBook(std::string filename);
    std::vector<std::string> getKnownProducts();
    std::vector<OrderBookEntry> getOrders(
        OrderBookType type,
        std::string products,
        std::string timestamp);
    void insertOrder(const OrderBookEntry &order);
    std::vector<OrderBookEntry> matchAsksToBids(std::string product, std::string timestamp);
    std::string getEarliestTime();
    std::string getNextTime(const std::string &timestamp);

    static double getHighPrice(std::vector<OrderBookEntry> &orders);
    static double getLowPrice(std::vector<OrderBookEntry> &orders);

    // Market Analysis and Statistics
    double get24HHigh(const std::string &product, const std::string &currentTimestamp);
    double get24HLow(const std::string &product, const std::string &currentTimestamp);
    double get24HVolume(const std::string &product, const std::string &currentTimestamp);
    std::vector<OrderBookEntry> getOrdersInLast24H(const std::string &product, const std::string &currentTimestamp);

private:
    std::vector<OrderBookEntry> orders;
};