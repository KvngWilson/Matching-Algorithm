# C++ Modular Order Matching Engine

**Author:** Wilson

A single-writer, deterministic continuous limit-order-book prototype with three
allocation policies: PriceTime, ProRata and Hybrid. The stability baseline uses
one authoritative implementation under `src/`. It is a simulator, not a live
financial exchange.

## Build and test

Requires CMake 3.16+, C++17, and GCC or Clang with unsigned 128-bit integer support

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/main 2020317.csv PriceTime
./build/main 2020317.csv ProRata
./build/main 2020317.csv Hybrid
```

Sanitizer build:

```bash
cmake -S . -B build-asan -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug -DEXCHANGE_SANITIZERS=ON
cmake --build build-asan --parallel
ctest --test-dir build-asan --output-on-failure
```

## Stable matching contract

- `EventType` describes the command; `Event::side` describes buy (`bid`) or sell (`ask`).
- `Order::price`, `Order::amount`, `Event::price`, and `Event::quantity` are **raw unsigned integer units**, with scale 100,000,000. Use `parseUnits("0.75")` at the decimal boundary, not implicit double-to-integer conversion. Inputs above eight decimal places, negative numbers and overflows are rejected by the decimal parser.
- Each book belongs to one instrument. The CSV replay creates a separate book for each product. Arrival order (not timestamp text) determines FIFO priority. IDs must be unique among active orders in a book; historical ID deduplication is not implemented.
- Each incoming limit order consumes crossing prices best-first at the maker price. Unfilled quantity rests at its limit. `MatchResult` contains acceptance, filled quantity, remaining quantity and individual maker/taker executions. Cancel requires matching product, ID, and zero price and quantity; modify is explicitly rejected.
- Pro-rata uses exact wide integer arithmetic and FIFO tie-breaking for equal remainders. Hybrid uses FIFO basis points (0–10000) and a minimum FIFO quantity in raw units, then apportions against remaining liquidity. Set the minimum to zero for a pure pro-rata configuration.
- Sparse ordered price levels support the supplied eight-decimal crypto dataset and high prices without a dense array. A heap-backed fixed pool provides 65,536 nodes per book; new commands are conservatively rejected at full capacity, even when marketable. Insertion/removal of price levels is O(log P); ID lookup is average O(1). Allocations and map/hash nodes remain on the hot path.
- `OrderBook::insertOrder` is a low-level resting-order operation; use `MatchingEngineCore::processEvent` for normal submission. Do not mutate exposed order-node pointers. The matching core is single-writer; intake has a bounded mutex-protected queue, not a lock-free implementation.
- Allocation or memory exceptions are session-fatal; the core does not provide transactional rollback across price levels. Discard and reconstruct state before resuming.

## CSV simulator

The executable replays the supplied five-field CSV (timestamp, product, side, price, quantity) in file order. It reports acceptance, trades and final top-of-book per instrument. It fails on malformed rows rather than silently dropping them. This replaces the incompatible legacy interactive CLI; no wallet operations or trade settlement occur in replay. The CSV has no cancel or amend messages and is not proof of live exchange behavior.

## Persistence

`PersistenceJournal` and `PersistenceModule` write versioned `E1` command records
including side and username. Replay rejects malformed or incomplete records.
Snapshots use a separate `S1` file and staged restoration; invalid snapshots
leave the destination book unchanged. The snapshot includes instrument and FIFO
order and is replaced via same-directory rename. Persistence is a single-writer
local utility, not wired into a durable command acknowledgment protocol. Replay
from the full journal or load a standalone snapshot; do not replay the entire
journal on top of a snapshot. No snapshot sequence, checksum, fsync, atomic
matching/ledger commit, or old-format migration is provided. Archive old journal
files before using this baseline. Asynchronous persistence is disabled.

## Status and remaining work

The build includes unit, allocation, persistence, queue, deterministic stress,
and three CSV replay tests. Assertions remain enabled in Release tests. The
GitHub workflow runs GCC Release and Clang ASan/UBSan Debug builds.

Wallet checks are demo-only and settlement and 24-hour market aggregation fail
explicitly until implemented. Reserved balances, account authorization, immutable
ledger, self-trade prevention, order amendment, market orders and time-in-force,
sequence-based crash recovery, production protocols and bounded allocation-free
execution remain future work. The previous latency (1 ms) and throughput
(500,000 orders/s) figures are objectives, not verified benchmark results.

## License

MIT
