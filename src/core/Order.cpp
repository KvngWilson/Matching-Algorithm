#include "Order.h"
#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>
Order::Order(uint64_t id, Price price, Quantity amount, const std::string& timestamp,
             const std::string& product, OrderBookType type, const std::string& username)
    : id(id), price(price), amount(amount), timestamp(timestamp), product(product), type(type), username(username) {}
OrderBookType Order::stringToOrderBookType(const std::string& s) {
    std::string val = s;
    std::transform(val.begin(), val.end(), val.begin(), [](unsigned char c){ return std::tolower(c); });
    if (val == "bid") return OrderBookType::bid;
    if (val == "ask" || val == "offer") return OrderBookType::ask;
    return OrderBookType::unknown;
}
uint64_t parseUnits(const std::string& input) {
    uint64_t value = 0;
    unsigned fractional = 0;
    bool dot = false, digit = false;
    auto append = [&](unsigned d) {
        if (value > (std::numeric_limits<uint64_t>::max() - d)/10) throw std::out_of_range("decimal overflow");
        value = value*10+d;
    };
    for (char c : input) {
        if (c == '.' && !dot) { dot = true; continue; }
        if (c < '0' || c > '9') throw std::invalid_argument("invalid decimal");
        digit = true;
        if (dot && ++fractional > 8) throw std::invalid_argument("more than eight decimal places");
        append(static_cast<unsigned>(c-'0'));
    }
    if (!digit) throw std::invalid_argument("empty decimal");
    while (fractional++ < 8) append(0);
    return value;
}
std::string formatUnits(uint64_t units) {
    auto fraction = std::to_string(UNIT_SCALE + units % UNIT_SCALE).substr(1);
    return std::to_string(units / UNIT_SCALE) + "." + fraction;
}
