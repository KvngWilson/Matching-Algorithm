#include "CSVReader.h"
#include <fstream>
#include <stdexcept>
std::vector<std::string> CSVReader::tokenize(const std::string& line,char separator) {
    std::vector<std::string> tokens; size_t start=0;
    for (;;) { auto end=line.find(separator,start); tokens.push_back(line.substr(start,end-start)); if(end==std::string::npos) break; start=end+1; }
    return tokens;
}
Order CSVReader::stringsToOBE(const std::string& price,const std::string& amount,const std::string& timestamp,const std::string& product,OrderBookType side,const std::string& username) {
    Order o{0,parseUnits(price),parseUnits(amount),timestamp,product,side,username};
    if(!o.price || !o.amount || o.amount>MAX_ORDER_QUANTITY || !validSide(side) || product.empty()) throw std::invalid_argument("invalid order");
    return o;
}
std::vector<Order> CSVReader::readCSV(const std::string& filename) {
    std::ifstream in(filename); if(!in) throw std::runtime_error("cannot open CSV: "+filename);
    std::vector<Order> orders; std::string line; size_t lineNo=0;
    while(std::getline(in,line)) {
        ++lineNo; if(!line.empty() && line.back()=='\r') line.pop_back(); if(line.empty()) continue;
        try {
            auto t=tokenize(line,','); if(t.size()!=5) throw std::invalid_argument("expected five fields");
            auto order=stringsToOBE(t[3],t[4],t[0],t[1],Order::stringToOrderBookType(t[2]));
            order.id=lineNo; orders.push_back(std::move(order));
        } catch(const std::exception& e) { throw std::runtime_error("CSV line "+std::to_string(lineNo)+": "+e.what()); }
    }
    if(in.bad()) throw std::runtime_error("CSV read failed");
    return orders;
}
