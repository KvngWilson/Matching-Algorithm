// OrderIntakeService.h
#pragma once
#include "IOrderIntakeService.h"
#include "Order.h"

class OrderIntakeService : public IOrderIntakeService
{
public:
    void submit(Order &&order) override
    {
        // Intake logic (CLI/CSV/API)
    }
};
