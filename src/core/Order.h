#pragma once
#include <cstdint>
#include <string>

using Price = uint64_t;
using Quantity = uint64_t;
// Decimal boundary: eight digits for both price and quantity. Core uses raw units.
constexpr uint64_t UNIT_SCALE = 100000000;
constexpr Quantity MAX_ORDER_QUANTITY = UINT64_MAX;
using WideQuantity = unsigned __int128;
enum class OrderBookType { bid, ask, offer, unknown };
inline bool validSide(OrderBookType side) {
    return side == OrderBookType::bid || side == OrderBookType::ask;
}
struct Order {
    uint64_t id{};
    Price price{};
    Quantity amount{};
    std::string timestamp;
    std::string product;
    OrderBookType type{OrderBookType::unknown};
    std::string username{"dataset"};
    Order() = default;
    Order(uint64_t id, Price price, Quantity amount, const std::string& timestamp,
          const std::string& product, OrderBookType type, const std::string& username = "dataset");
    static OrderBookType stringToOrderBookType(const std::string& s);
};
uint64_t parseUnits(const std::string& input);
std::string formatUnits(uint64_t units);
