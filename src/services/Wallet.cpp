#include "Wallet.h"
#include "Order.h"
#include <vector>
#include <stdexcept>
#include "CSVReader.h"

Wallet::Wallet() {};

void Wallet::insertCurrency(std::string type, double amount)
{
    if (amount < 0)
    {
        throw std::invalid_argument("Amount must be non-negative");
    }
    if (currencies.count(type) == 0)
    {
        currencies[type] = 0;
    }
    currencies[type] += amount;
}

bool Wallet::containsCurrency(std::string type, double amount)
{
    if (amount < 0)
        return false;
    if (currencies.count(type) == 0)
        return false;
    return currencies[type] >= amount;
}

bool Wallet::removeCurrency(std::string type, double amount)
{
    if (!containsCurrency(type, amount))
        return false;
    currencies[type] -= amount;
    return true;
}

void Wallet::processSale(Order &sale)
{
    // Dummy implementation: add/remove based on sale type
    // TODO: update logic for actual sale processing
    currencies[sale.product] += sale.amount * sale.price;
    currencies[sale.product] -= sale.amount;
}

// Checks if the wallet can fulfill the given order
bool Wallet::canFulfillOrder(Order order)
{
    if (order.type == OrderBookType::ask || order.orderType == OrderBookType::asksale)
    {
        // For asks, must have at least order.amount of the base currency
        std::vector<std::string> currs = CSVReader::tokenize(order.product, '/');
        if (currs.size() < 1)
            return false;
        return containsCurrency(currs[0], order.amount);
    }
    else if (order.type == OrderBookType::bid || order.type == OrderBookType::bidsale)
    {
        // For bids, must have at least order.amount * order.price of the quote currency
        std::vector<std::string> currs = CSVReader::tokenize(order.product, '/');
        if (currs.size() < 2)
            return false;
        return containsCurrency(currs[1], order.amount * order.price);
    }
    return false;
}

std::string Wallet::toString()
{
    std::string s;
    for (const auto &pair : currencies)
    {
        s += pair.first + " : " + std::to_string(pair.second) + "\n";
    }
    return s;
}

std::ostream &operator<<(std::ostream &os, Wallet &wallet)
{
    os << wallet.toString();
    return os;
}
