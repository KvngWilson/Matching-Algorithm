// TestingSimulation.cpp
#include "TestingSimulation.h"
#include <iostream>
#include <random>
#include <chrono>

TestingSimulation::TestingSimulation() {}
TestingSimulation::~TestingSimulation() {}

void TestingSimulation::replayEvents(const std::vector<Event>& events) {
    if (events.empty()) {
        std::cerr << "TestingSimulation: No events to replay." << std::endl;
        return;
    }
    for (const auto& evt : events) {
        // For demo: print replayed event
        std::cout << "Replay event: " << evt.orderId << " type " << static_cast<int>(evt.type) << std::endl;
        // Edge case: check for valid orderId
        if (evt.orderId == 0) {
            std::cerr << "TestingSimulation: Invalid orderId encountered." << std::endl;
        }
    }
}

void TestingSimulation::fuzzTest(int numEvents) {
    if (numEvents <= 0) {
        std::cerr << "TestingSimulation: numEvents must be positive." << std::endl;
        return;
    }
    std::mt19937 rng(std::random_device{}());
    for (int i = 0; i < numEvents; ++i) {
        Event evt;
        evt.type = static_cast<EventType>(rng() % 3); // New, Cancel, Modify
        evt.orderId = rng();
        evt.price = rng() % 10000;
        evt.quantity = rng() % 100;
        evt.product = "BTCUSD";
        evt.timestamp = "2026-03-16 12:00:00";
        std::cout << "Fuzz event: " << evt.orderId << " type " << static_cast<int>(evt.type) << std::endl;
        // Edge case: check for valid quantity
        if (evt.quantity == 0) {
            std::cerr << "TestingSimulation: Zero quantity in fuzz event." << std::endl;
        }
    }
}

void TestingSimulation::benchmarkMatching(int numEvents) {
    if (numEvents <= 0) {
        std::cerr << "TestingSimulation: numEvents must be positive for benchmarking." << std::endl;
        return;
    }
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < numEvents; ++i) {
        // Simulate matching (placeholder)
        // Edge case: simulate error
        if (i < 0) {
            std::cerr << "TestingSimulation: Invalid event index." << std::endl;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Benchmark: " << numEvents << " events in "
              << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << " us" << std::endl;
}
