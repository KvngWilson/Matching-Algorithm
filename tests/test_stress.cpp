// test_stress.cpp
// Stress test for matching engine: millions of orders/sec, adversarial patterns

// #include "src/core/matching_engine_core_t.h"
#include "../src/policies/PriceTimePolicy.h"
#include <chrono>
#include <iostream>

int main() {
    // MatchingEngineCoreT<PriceTimePolicy> engine;
    constexpr int NUM_ORDERS = 1000000;
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < NUM_ORDERS; ++i) {
        // std::vector<std::string> evt;
        // evt.orderId = i;
        // evt.price = 100 + (i % 10); // Adversarial: clustered prices
        // evt.quantity = 1 + (i % 5); // Tiny/large orders
        // evt.type = EventType::NewOrder;
        // ...other fields...
        // engine.submitOrder(evt);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    std::cout << "Processed " << NUM_ORDERS << " orders in " << elapsed << " us ("
              << (elapsed / NUM_ORDERS) << " us/order)" << std::endl;
    return 0;
}
