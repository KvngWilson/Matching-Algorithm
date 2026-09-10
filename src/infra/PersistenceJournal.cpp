// PersistenceJournal.cpp
#include "PersistenceJournal.h"
#include <fstream>
#include <iostream>

PersistenceJournal::PersistenceJournal(const std::string& filename)
    : journalFilename(filename) {}

PersistenceJournal::~PersistenceJournal() {}

void PersistenceJournal::appendEvent(const Event& evt) {
    buffer.push_back(evt);
    // For demo: append to file (simple serialization)
    std::ofstream ofs(journalFilename, std::ios::app);
    if (ofs) {
        ofs << static_cast<int>(evt.type) << "," << evt.orderId << "," << evt.price << "," << evt.quantity << "," << evt.product << "," << evt.timestamp << "\n";
    }
}

std::vector<Event> PersistenceJournal::replayJournal() {
    std::vector<Event> events;
    std::ifstream ifs(journalFilename);
    std::string line;
    while (std::getline(ifs, line)) {
        // Simple CSV parsing for demo
        Event evt;
        size_t pos = 0;
        std::vector<std::string> tokens;
        while ((pos = line.find(",")) != std::string::npos) {
            tokens.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        tokens.push_back(line);
        if (tokens.size() >= 6) {
            evt.type = static_cast<EventType>(std::stoi(tokens[0]));
            evt.orderId = std::stoull(tokens[1]);
            evt.price = std::stoul(tokens[2]);
            evt.quantity = std::stoul(tokens[3]);
            evt.product = tokens[4];
            evt.timestamp = tokens[5];
            events.push_back(evt);
        }
    }
    return events;
}
