#pragma once

#include "OrderBookEntry.h"
#include <string>
#include <vector>

class CSVReader
{
public:
    CSVReader();
    static std::vector<OrderBookEntry> readCSV(std::string csvFile);
    static std::vector<std::string> tokenize(std::string csvLine, char separator);
    static OrderBookEntry stringsToOBE(
        std::string price,
        std::string amount,
        std::string timestamp,
        std::string product,
        OrderBookType orderType,
        std::string username = "dataset");
};