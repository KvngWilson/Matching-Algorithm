#pragma once
#include "Order.h"
#include <vector>
class CSVReader {
public:
    static std::vector<Order> readCSV(const std::string& filename);
    static std::vector<std::string> tokenize(const std::string& line, char separator);
    static Order stringsToOBE(const std::string& price,const std::string& amount,const std::string& timestamp,
                              const std::string& product,OrderBookType side,const std::string& username="dataset");
};
