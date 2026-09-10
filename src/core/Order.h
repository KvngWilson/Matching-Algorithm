// Order.h

#pragma once
#include <string>
#include <cstdint>

enum class OrderBookType
{
    bid,
    ask,
    offer,
    unknown
};

struct Order
{
    Order();
    Order(uint64_t id,
          double price,
          double amount,
          const std::string &timestamp,
          const std::string &product,
          OrderBookType type,
          const std::string &username = "dataset");
    uint64_t id;
    double price;
    double amount;
    std::string timestamp;
    std::string product;
    OrderBookType type;
    std::string username;

    static OrderBookType stringToOrderBookType(const std::string &s);
};