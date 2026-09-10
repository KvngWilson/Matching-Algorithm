# C++ Modular Order Matching Engine

**Author:** Wilson

## Overview
This project implements a high-performance, modular order matching engine in C++ for financial markets. It features CSV-based order intake, policy-driven matching (PriceTime, ProRata, Hybrid), market data aggregation, wallet management, and persistence. The design prioritizes performance, maintainability, and scalability.

## Performance Targets
- **Latency:** ≤ 1ms per order (end-to-end)
- **Throughput:** ≥ 500,000 orders/sec (sustained)

## Features
- CSV file parsing for order data
- Modular order book management (add, match, cancel, query)
- Policy-based matching (PriceTime, ProRata, Hybrid)
- Market statistics aggregation
- Wallet management
- Persistence via journaling and snapshotting
- Command-line interface
- Layered, event-driven architecture
- Lock-free queues and single-threaded matching loop
- Dual-mode support: simulation (OOP) and low-latency (template-based)

## Refactored Folder Structure
```
/core/           # Interfaces and policies for matching engine
/application/    # Service and processor interfaces
/infrastructure/ # Persistence, recovery, event logging, market data publishing
/src/            # Implementation files for all modules
/docs/           # Architecture, performance, refactoring, and flow diagrams
/tests/          # Unit and integration tests
```

## Module Boundaries
- **Core:** Matching logic, order book, order definitions, policy abstraction
- **Application:** Command processing, order intake, wallet service
- **Infrastructure:** Persistence, recovery, event log, market data publishing
- **Policies:** Matching strategies (allocation only)
- **Services:** Wallet, market stats
- **IO:** CSV, CLI

## How to Build
1. Ensure you have CMake and a C++ compiler (e.g., g++) installed.
2. Build with CMake:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

## Refactoring & Architecture
- See docs/refactoring_plan.md for prioritized steps and code templates.
- See docs/perf_analysis.md for performance targets and architecture review.
- See docs/flow_diagram.md for system flow diagram.
- See docs/architecture_dual_mode.md for dual-mode design.

## Testing
- All tests are located in /tests/ by module.
- Use GoogleTest or Catch2 for unit/integration tests.

## Project Status
All modules are refactored, minimal, and purposeful. Redundant and legacy files have been removed. Code style, documentation, error handling, and test coverage are up to date.

## Testing
Tests are automated and cover unit, integration, and edge cases. See /tests/ for details.

## License
MIT
