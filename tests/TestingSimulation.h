// TestingSimulation.h
// Provides deterministic replay, fuzz, and benchmarking tools
#pragma once
#include <vector>
#include "Event.h"

/**
 * @brief TestingSimulation provides deterministic replay, fuzz, and benchmarking tools for the matching engine.
 */
class TestingSimulation {
public:
    /**
     * @brief Default constructor.
     */
    TestingSimulation();
    /**
     * @brief Destructor.
     */
    ~TestingSimulation();

    /**
     * @brief Deterministic replay of events.
     */
    void replayEvents(const std::vector<Event>& events);
    /**
     * @brief Fuzz testing with random events.
     */
    void fuzzTest(int numEvents);
    /**
     * @brief Latency benchmarking for matching.
     */
    void benchmarkMatching(int numEvents);
};
