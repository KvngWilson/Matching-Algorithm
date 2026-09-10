// EventLog.h
#pragma once
#include <vector>
#include "Event.h"

class EventLog {
public:
    void append(const Event& evt) {
        log_.push_back(evt);
    }
    const std::vector<Event>& getLog() const { return log_; }
private:
    std::vector<Event> log_;
};
