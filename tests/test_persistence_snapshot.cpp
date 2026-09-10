// test_persistence_snapshot.cpp
// Integration test for PersistenceModule and SnapshotManager
#include "../src/infra/PersistenceModule.h"
#include "../src/infra/SnapshotManager.h"
#include "../src/core/OrderBook.h"
#include <cassert>
#include <iostream>

int main() {
    OrderBook book;
    book.addOrder(1, 100.0, 10, "BTCUSD", "2026-03-17 10:00:00");
    book.addOrder(2, 101.0, 20, "BTCUSD", "2026-03-17 10:01:00");
    PersistenceModule pm("journal.txt");
    pm.appendEvent({1, EventType::NewOrder, 100.0, 10, "BTCUSD", "2026-03-17 10:00:00"});
    pm.appendEvent({2, EventType::NewOrder, 101.0, 20, "BTCUSD", "2026-03-17 10:01:00"});
    auto events = pm.replayJournal();
    assert(events.size() == 2);
    SnapshotManager sm("snapshot.txt");
    sm.saveSnapshot(book);
    OrderBook loadedBook;
    bool loaded = sm.loadSnapshot(loadedBook);
    assert(loaded);
    // ...assert loadedBook state matches original...
    std::cout << "Persistence/Snapshot integration test PASSED." << std::endl;
    return 0;
}
