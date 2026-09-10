// PersistenceJournal.h
// Append-only event log for crash recovery and replay
#pragma once
#include <vector>
#include <string>
#include "OrderBook.h"
#include "Event.h"

/**
 * @brief PersistenceJournal handles journaling and snapshotting for crash recovery and replay.
 */
class PersistenceJournal
{
public:
public:
    /**
     * @brief Constructor. Initializes journal with filename.
     */
    PersistenceJournal(const std::string &filename);
    /**
     * @brief Destructor.
     */
    ~PersistenceJournal();

    /**
     * @brief Appends an event to the journal.
     */
    void appendEvent(const Event &evt);
    /**
     * @brief Replays journal from file.
     */
    std::vector<Event> replayJournal();

private:
    std::string journalFilename; ///< Journal file name
    std::vector<Event> buffer;   ///< In-memory buffer for demo
};
