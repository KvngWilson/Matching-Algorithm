#include "Order.h"
#include <algorithm>

Order::Order() : id(0), price(0.0), amount(0.0), timestamp(""), product(""), type(OrderBookType::unknown), username("") {}

Order::Order(uint64_t id,
             double price,
             double amount,
             const std::string &timestamp,
             const std::string &product,
             OrderBookType type,
             const std::string &username)
    : id(id),
      price(price),
      amount(amount),
      timestamp(timestamp),
      product(product),
      type(type),
      username(username) {}

OrderBookType Order::stringToOrderBookType(const std::string &s)
{
    std::string val = s;
    std::transform(val.begin(), val.end(), val.begin(), ::tolower);

    if (val == "bid")
        return OrderBookType::bid;
    if (val == "ask")
        return OrderBookType::ask;

    return OrderBookType::unknown;
}