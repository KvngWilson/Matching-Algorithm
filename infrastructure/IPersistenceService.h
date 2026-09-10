// IPersistenceService.h
#pragma once
#include "Event.h"

class IPersistenceService {
public:
    virtual void appendEvent(const Event& evt) = 0;
    virtual void snapshot() = 0;
    virtual void replay() = 0;
};
