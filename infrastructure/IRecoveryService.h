// IRecoveryService.h
#pragma once
#include "Event.h"

class IRecoveryService {
public:
    virtual void recover() = 0;
};
