#include "../core/MatchingEngine.h"
#include "../policies/PriceTimePolicy.h"
#pragma once



#include "../infra/PersistenceModule.h"
#include "../core/OrderBook.h"
#include "../core/Order.h"
#include "../services/Wallet.h"

/**
 * @brief MerkelMain is the main application class for the matching engine CLI.
 *        Handles user interaction, menu navigation, and delegates to engine core.
 */
class MerkelMain
{
public:
    /**
     * @brief Default constructor.
     */
    MerkelMain() = default;
    /**
     * @brief Initializes the application and starts the main loop.
     */
    void init();

private:
    /** Prints the main menu. */
    void printMenu();
    /** Prints help information. */
    void printHelp();
    /** Prints market statistics. */
    void printMarketStats();
    /** Handles entering an offer. */
    void enterOffer();
    /** Handles entering a bid. */
    void enterBid();
    /** Prints wallet information. */
    void printWallet();
    /** Advances to the next timeframe. */
    void gotoNextTimeframe();
    /** Gets user option from input. */
    int getUserOption();
    /** Processes the selected user option. */
    void processUserOption(int userOption);
    std::string currentTime; ///< Current timestamp
    std::string getNextTime; ///< Next timestamp

    OrderBook orderBook{}; ///< Main order book
    MatchingEngineCore<PriceTimePolicy> engine{orderBook}; ///< Engine core for matching
    PersistenceModule persistence{"journal.log"}; ///< Persistence module for journaling

    Wallet wallet{}; ///< User wallet
};