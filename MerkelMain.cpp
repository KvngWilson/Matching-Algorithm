#include <iostream>
#include "MerkelMain.h"

void MerkelMain::init()
{
    wallet.insertCurrency("BTC", 10);
    int input;
    while (true)
    {
        /** Call function to start simulation */
        currentTime = orderBook.getEarliestTime();
        printMenu();
        input = getUserOption();
        processUserOption(input);
    };
}

void MerkelMain::printMenu()
{
    std::cout << "Current time: " << currentTime << std::endl;
    // print help
    std::cout << "1: print help" << std::endl;
    // print exchange stats
    std::cout << "2: Print exchange stats" << std::endl;
    // make an offer
    std::cout << "3: Make an offer" << std::endl;
    // make a bid
    std::cout << "4: Make a bid" << std::endl;
    // print wallet
    std::cout << "5: Print wallet" << std::endl;
    // continue
    std::cout << "6: Continue" << std::endl;

    std::cout << " \n ===============" << std::endl;
}

void MerkelMain::printHelp()
{
    std::cout << "Help - your aim is to make money!" << std::endl;
    std::cout << "Analyse the market and make bids" << std::endl;
    std::cout << "and offers." << std::endl;
}

void MerkelMain::printMarketStats()
{
    std::cout << "Market stats" << std::endl;

    for (const std::string &p : orderBook.getKnownProducts())
    {
        std::cout << "Product: " << p << std::endl;

        std::vector<OrderBookEntry> entries = orderBook.getOrders(OrderBookType::offer, p, currentTime);
        std::cout << "Offers seen: " << entries.size() << std::endl;
        std::cout << "Max Offer: " << OrderBook::getHighPrice(entries) << std::endl;
        std::cout << "Min Offer: " << OrderBook::getLowPrice(entries) << std::endl;

        entries = orderBook.getOrders(OrderBookType::bid, p, currentTime);
        std::cout << "Bids seen: " << entries.size() << std::endl;
        std::cout << "Max Bid: " << OrderBook::getHighPrice(entries) << std::endl;
        std::cout << "Min Bid: " << OrderBook::getLowPrice(entries) << std::endl;

        double minOffer, maxBid, spread;
        std::vector<OrderBookEntry> offerEntries = orderBook.getOrders(OrderBookType::offer, p, currentTime);
        std::vector<OrderBookEntry> bidEntries = orderBook.getOrders(OrderBookType::bid, p, currentTime);
        minOffer = OrderBook::getLowPrice(offerEntries);
        maxBid = OrderBook::getHighPrice(bidEntries);
        spread = minOffer - maxBid;

        std::cout << "Spread: " << spread << std::endl;
        // 24H Market Statistics
        std::cout << "24H High: " << orderBook.get24HHigh(p, currentTime) << std::endl;
        std::cout << "24H Low: " << orderBook.get24HLow(p, currentTime) << std::endl;
        std::cout << "24H Volume: " << orderBook.get24HVolume(p, currentTime) << std::endl;
    };
}

void MerkelMain::enterOffer()
{
    std::cout << "Enter offer - product, price, amount e.g ETH/BTC, 200, 0.5" << std::endl;
    std::string input;
    std::getline(std::cin, input);

    std::vector<std::string> tokens = CSVReader::tokenize(input, ',');
    // Robust input checking
    if (tokens.size() != 3)
    {
        std::cout << "Invalid input format. Please enter product, price, amount separated by commas." << std::endl;
        return;
    }

    try
    {
        OrderBookEntry obe = CSVReader::stringsToOBE(
            tokens[1], // price
            tokens[2], // amount
            currentTime,
            tokens[0], // product
            OrderBookType::offer,
            "simuser"
        );
        if (wallet.canFulfillOrder(obe)) {
            std::cout << "Wallet looks good." << std::endl;
            orderBook.insertOrder(obe);
            std::cout << "Offer entered successfully." << std::endl;
        } else {
            std::cout << "Wallet has insufficient funds." << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Failed to process offer: " << e.what() << std::endl;
    }
}

void MerkelMain::enterBid()
{
    std::cout << "Enter bid - product, price, amount e.g ETH/BTC, 200, 0.5" << std::endl;
    std::string input;
    std::getline(std::cin, input);

    std::vector<std::string> tokens = CSVReader::tokenize(input, ',');
    // Robust input checking
    if (tokens.size() != 3)
    {
        std::cout << "Invalid input format. Please enter product, price, amount separated by commas." << std::endl;
        return;
    }

    try
    {
        OrderBookEntry obe = CSVReader::stringsToOBE(
            tokens[1], // price
            tokens[2], // amount
            currentTime,
            tokens[0], // product
            OrderBookType::bid,
            "simuser"
        );
        if (wallet.canFulfillOrder(obe)) {
            std::cout << "Wallet looks good." << std::endl;
            orderBook.insertOrder(obe);
            std::cout << "Bid entered successfully." << std::endl;
        } else {
            std::cout << "Wallet has insufficient funds." << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Failed to process bid: " << e.what() << std::endl;
    }
}

void MerkelMain::printWallet()
{
    std::cout << wallet << std::endl;
}

void MerkelMain::gotoNextTimeframe()
{
    std::cout << "Going to next time frame." << std::endl;
    for (std::string &p : orderBook.getKnownProducts())
    {
        std::cout << "matching " << p << std::endl;
        std::vector<OrderBookEntry> sales = orderBook.matchAsksToBids(p, currentTime);
        std::cout << "Sales: " << sales.size() << std::endl;
        for (OrderBookEntry &sale : sales)
        {
            std::cout << "Sale price: " << sale.price << " amount " << sale.amount << std::endl;
                if (sale.username == "simuser") {
                    wallet.processSale(sale);
                }
        }
    }
    std::string nextTime = orderBook.getNextTime(currentTime);
    if (nextTime == currentTime)
    {
        std::cout << "No more future timeframes. Staying at current time: " << currentTime << std::endl;
    }
    else
    {
        currentTime = nextTime;
        std::cout << "Advanced to next time frame: " << currentTime << std::endl;
    }
}
int MerkelMain::getUserOption()
{
    int userOption = 0;
    std::string line;
    std::cout << "Type in 1-6" << std::endl;
    std::getline(std::cin, line);
    try
    {
        userOption = std::stoi(line);
    }
    catch (const std::exception &e)
    {
    }

    std::cout << "You chose: " << userOption << std::endl;
    return userOption;
}

void MerkelMain::processUserOption(int userOption)
{
    switch (userOption)
    {
    case 1:
        printHelp();
        break;
    case 2:
        printMarketStats();
        break;
    case 3:
        enterOffer();
        break;
    case 4:
        enterBid();
        break;
    case 5:
        printWallet();
        break;
    case 6:
        gotoNextTimeframe();
        break;
    default:
        std::cout << "Invalid choice. Choose 1-6" << std::endl;
    }
}