#pragma once

#include "OrderBook.h"
#include "Wallet.h"

class MerkelMain
{
public:
    MerkelMain() = default;
    void init();

private:
    void printMenu();
    void printHelp();
    void printMarketStats();
    void enterOffer();
    void enterBid();
    void printWallet();
    void gotoNextTimeframe();
    int getUserOption();
    void processUserOption(int userOption);
    std::string currentTime;
    std::string getNextTime;
    Wallet wallet{};

    OrderBook orderBook{"2020317.csv"};
};