// Order Intake Module
// Handles validation, normalization, and queuing of incoming orders

#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <atomic>
#include <vector>
#include "src/core/order_book.h"
#include "src/core/Event.h"

/**
 * @brief OrderIntake handles validation, normalization, and queuing of incoming orders for the matching engine.
 */
class OrderIntake
{
public:
    /**
     * @brief Default constructor.
     */
    OrderIntake();
    /**
     * @brief Destructor.
     */
    ~OrderIntake();

    /**
     * @brief Validates incoming order event.
     */
    bool validateOrder(const Event &evt) const;
    /**
     * @brief Normalizes incoming order event.
     */
    void normalizeOrder(Event &evt) const;

    /**
     * @brief Queues order for matching engine.
     */
    void enqueueOrder(const Event &evt);

    /**
     * @brief Retrieves next order event (thread-safe).
     */
    bool getNextOrder(Event &evt);

private:
    std::vector<Event> orderQueue; ///< Order event queue
    std::atomic<size_t> head;      ///< Queue head index
    std::atomic<size_t> tail;      ///< Queue tail index
};
