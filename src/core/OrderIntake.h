#pragma once
#include "Event.h"
#include <deque>
#include <mutex>
class OrderIntake {
public:
    bool validateOrder(const Event& evt) const;
    void normalizeOrder(Event& evt) const;
    void enqueueOrder(const Event& evt);
    bool getNextOrder(Event& evt);
private:
    std::deque<Event> queue_;
    std::mutex mutex_;
};
