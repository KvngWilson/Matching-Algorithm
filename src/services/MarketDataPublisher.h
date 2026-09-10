// MarketDataPublisher.h
// Publishes book updates and trade events to downstream consumers

#pragma once

#include <string>
#include <vector>
#include "../core/OrderBook.h"
#include "Event.h"

/**
 * @brief MarketDataPublisher handles publishing book updates and trades to subscribers.
 */
class MarketDataPublisher {
public:
public:
    /**
     * @brief Default constructor.
     */
    MarketDataPublisher();
    /**
     * @brief Destructor.
     */
    ~MarketDataPublisher();

    /**
     * @brief Publishes a book update event.
     */
    void publishBookUpdate(const Event& evt);
    /**
     * @brief Publishes a trade event.
     */
    void publishTrade(const Event& evt);

    /**
     * @brief Returns all published events.
     */
    const std::vector<Event>& getPublishedEvents() const;

private:
    std::vector<Event> publishedEvents; ///< Published events
};
