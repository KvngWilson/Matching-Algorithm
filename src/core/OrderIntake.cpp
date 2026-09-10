// OrderIntake.cpp

#include "OrderIntake.h"
#include <cmath>
#include <algorithm>
#include <iostream>

OrderIntake::OrderIntake() : head(0), tail(0) {}
OrderIntake::~OrderIntake() {}

bool OrderIntake::validateOrder(const Event& evt) const {
    // Example: check price, quantity, product
    if (evt.price == 0 || evt.quantity == 0 || evt.product.empty()) {
        std::cerr << "Invalid order: price, quantity, or product missing." << std::endl;
        return false;
    }
    // Add more validation as needed
    return true;
}

void OrderIntake::normalizeOrder(Event& evt) const {
    // Example: round price, normalize product name
    evt.price = static_cast<uint32_t>(std::round(evt.price));
    std::transform(evt.product.begin(), evt.product.end(), evt.product.begin(), ::toupper);
    // Add more normalization as needed
}

void OrderIntake::enqueueOrder(const Event& evt) {
    orderQueue.push_back(evt);
    tail.fetch_add(1, std::memory_order_relaxed);
}

bool OrderIntake::getNextOrder(Event& evt) {
    size_t h = head.load(std::memory_order_relaxed);
    if (h < tail.load(std::memory_order_relaxed)) {
        evt = orderQueue[h];
        head.fetch_add(1, std::memory_order_relaxed);
        return true;
    }
    return false;
}
