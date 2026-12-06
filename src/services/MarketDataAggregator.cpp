#include "MarketDataAggregator.h"
#include <stdexcept>
MarketDataAggregator::MarketDataAggregator() = default;
MarketDataAggregator::~MarketDataAggregator() = default;
double MarketDataAggregator::get24HHigh(const std::string&,const std::string&) {throw std::logic_error("24h aggregation not implemented");}
double MarketDataAggregator::get24HLow(const std::string&,const std::string&) {throw std::logic_error("24h aggregation not implemented");}
double MarketDataAggregator::get24HVolume(const std::string&,const std::string&) {throw std::logic_error("24h aggregation not implemented");}
std::vector<Order> MarketDataAggregator::getOrdersInLast24H(const std::string&,const std::string&) {throw std::logic_error("24h aggregation not implemented");}
