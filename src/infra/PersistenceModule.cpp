#include "PersistenceModule.h"
#include "PersistenceJournal.h"
#include "SnapshotManager.h"
PersistenceModule::PersistenceModule(const std::string& filename):journalFilename(filename) {}
PersistenceModule::~PersistenceModule() = default;
void PersistenceModule::appendEvent(const Event& e) { PersistenceJournal(journalFilename).appendEvent(e); }
std::vector<Event> PersistenceModule::replayJournal() { return PersistenceJournal(journalFilename).replayJournal(); }
void PersistenceModule::snapshot(const OrderBook& book) { saveSnapshot(book); }
void PersistenceModule::saveSnapshot(const OrderBook& book) { SnapshotManager(journalFilename+".snapshot").saveSnapshot(book); }
bool PersistenceModule::loadSnapshot(OrderBook& book) { return SnapshotManager(journalFilename+".snapshot").loadSnapshot(book); }
