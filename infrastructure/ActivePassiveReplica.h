// ActivePassiveReplica.h
#pragma once
#include "EventLog.h"
#include "IMatchingEngineCore.h"

class ActivePassiveReplica {
public:
    ActivePassiveReplica(IMatchingEngineCore& core, EventLog& log)
        : core_(core), log_(log) {}

    void consumeEventStream() {
        for (const auto& evt : log_.getLog()) {
            core_.processEvent(evt);
        }
    }
private:
    IMatchingEngineCore& core_;
    EventLog& log_;
};
