// MarketDataPublisher.cpp
#include "MarketDataPublisher.h"
#include <iostream>

MarketDataPublisher::MarketDataPublisher() {}
MarketDataPublisher::~MarketDataPublisher() {}

void MarketDataPublisher::publishBookUpdate(const Event& evt) {
    publishedEvents.push_back(evt);
    std::cout << "Published book update: " << evt.orderId << " at price " << evt.price << std::endl;
}

void MarketDataPublisher::publishTrade(const Event& evt) {
    publishedEvents.push_back(evt);
    std::cout << "Published trade: " << evt.orderId << " for product " << evt.product << std::endl;
}

const std::vector<Event>& MarketDataPublisher::getPublishedEvents() const {
    return publishedEvents;
}
