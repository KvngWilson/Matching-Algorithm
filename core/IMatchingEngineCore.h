// IMatchingEngineCore.h
#pragma once
#include "Event.h"

class IMatchingEngineCore {
public:
    virtual void processEvent(const Event& evt) = 0;
};
