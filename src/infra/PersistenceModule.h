// PersistenceModule.h
// Handles journaling and snapshotting for persistence
// PersistenceModule.h
// Handles journaling and snapshotting for persistence

#pragma once

#include <string>
#include <vector>
#include "OrderBook.h"
#include "Event.h"

class PersistenceModule
{
public:
    PersistenceModule(const std::string &filename);
    ~PersistenceModule();

    // Append event to journal
    void appendEvent(const Event &evt);
    // Replay journal from file
    std::vector<Event> replayJournal();
    // Snapshot order book state
    void snapshot(const OrderBook &book);
    void saveSnapshot(const OrderBook &book);
    bool loadSnapshot(OrderBook &book);

private:
    std::string journalFilename;
    std::vector<Event> buffer;
};
