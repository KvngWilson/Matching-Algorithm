#include <iostream>
#include <vector>
#include <string>
#include "MerkelMain.h"

MerkelMain::MerkelMain() {}

void MerkelMain::init()
{
    int input;
    while (true)
    {
        /* * Call function to start simulation */
        printMenu();
        input = getUserOption();
        processUserOption(input);
    };
}
void MerkelMain::printMenu()
{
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
    std::cout << "Market stats - not implemented yet" << std::endl;
}
void MerkelMain::enterOffer()
{
    std::cout << "Enter offer - not implemented yet" << std::endl;
}
void MerkelMain::enterBid()
{
    std::cout << "Enter bid - not implemented yet" << std::endl;
}
void MerkelMain::printWallet()
{
    std::cout << "Print wallet - not implemented yet" << std::endl;
}
void MerkelMain::goToNext()
{
    std::cout << "Go to next - not implemented yet" << std::endl;
}
int MerkelMain::getUserOption()
{
    int userOption;
    std::cout << "Type in 1-6" << std::endl;

    std::cin >> userOption;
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
        goToNext();
        break;
    default:
        std::cout << "Invalid choice. Choose 1-6" << std::endl;
    }
}