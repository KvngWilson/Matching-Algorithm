// SnapshotManager.h
// Periodically snapshots order book state for fast recovery
// SnapshotManager.h
// Periodically snapshots order book state for fast recovery

#pragma once

#include <string>
#include "OrderBook.h"

class SnapshotManager
{
public:
    SnapshotManager(const std::string &filename);
    ~SnapshotManager();

    // Save snapshot
    void saveSnapshot(const OrderBook &book);
    // Load snapshot
    bool loadSnapshot(OrderBook &book);

private:
    std::string snapshotFilename;
};
