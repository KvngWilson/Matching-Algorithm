#pragma once

#include <map>
#include <ostream>
#include <string>
#include "Order.h"

class Wallet
{
public:
    Wallet();
    void insertCurrency(std::string type, double amount);
    bool removeCurrency(std::string type, double amount);
    bool containsCurrency(std::string type, double amount);
    bool canFulfillOrder(Order order);
    void processSale(Order &sale);

    std::string toString();
    friend std::ostream &operator<<(std::ostream &os, Wallet &wallet);

private:
    std::map<std::string, double> currencies;
};