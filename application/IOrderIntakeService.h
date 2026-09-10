// IOrderIntakeService.h
#pragma once
#include "Order.h"

class IOrderIntakeService
{
public:
    virtual void submit(Order &&order) = 0;
};
