// MarketDataPublisher.cpp
#include "MarketDataPublisher.h"

MarketDataPublisher::MarketDataPublisher() {}
MarketDataPublisher::~MarketDataPublisher() {}

void MarketDataPublisher::publishBookUpdate(const Event& evt) {
    publishedEvents.push_back(evt);
}

void MarketDataPublisher::publishTrade(const Event& evt) {
    publishedEvents.push_back(evt);
}

const std::vector<Event>& MarketDataPublisher::getPublishedEvents() const {
    return publishedEvents;
}
