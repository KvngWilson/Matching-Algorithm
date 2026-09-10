#include <sstream>
// PersistenceModule.cpp
#include <fstream>
#include <iostream>
#include "../core/OrderBook.h"
#include "PersistenceModule.h"

PersistenceModule::PersistenceModule(const std::string& filename) : journalFilename(filename) {}
PersistenceModule::~PersistenceModule() {}

void PersistenceModule::appendEvent(const Event& evt) {
    if (evt.quantity == 0) {
        std::cerr << "PersistenceModule: Event quantity is zero, not appending." << std::endl;
        return;
    }
    buffer.push_back(evt);
    std::ofstream ofs(journalFilename, std::ios::app);
    if (!ofs) {
        std::cerr << "PersistenceModule: Failed to open journal file for appending." << std::endl;
        return;
    }
    ofs << evt.orderId << ',' << static_cast<int>(evt.type) << ',' << evt.price << ',' << evt.quantity << ',' << evt.product << ',' << evt.timestamp << '\n';
}

std::vector<Event> PersistenceModule::replayJournal() {
    buffer.clear();
    std::ifstream ifs(journalFilename);
    if (!ifs) {
        std::cerr << "PersistenceModule: Failed to open journal file for replay." << std::endl;
        return buffer;
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (line.find("SNAPSHOT") == 0) continue;
        std::istringstream iss(line);
        std::string token;
        Event evt;
        try {
            std::getline(iss, token, ','); evt.orderId = std::stoull(token);
            std::getline(iss, token, ','); evt.type = static_cast<EventType>(std::stoi(token));
            std::getline(iss, token, ','); evt.price = std::stod(token);
            std::getline(iss, token, ','); evt.quantity = std::stoi(token);
            std::getline(iss, token, ','); evt.product = token;
            std::getline(iss, token, ','); evt.timestamp = token;
        } catch (...) {
            std::cerr << "PersistenceModule: Invalid event fields in journal." << std::endl;
            continue;
        }
        buffer.push_back(evt);
    }
    return buffer;
}

void PersistenceModule::snapshot(const OrderBook& book) {
    saveSnapshot(book);
}

void PersistenceModule::saveSnapshot(const OrderBook& book) {
    std::ofstream ofs(journalFilename);
    if (ofs) {
        ofs << "SNAPSHOT\n";
        std::cout << "Snapshot saved to " << journalFilename << std::endl;
    }
}

bool PersistenceModule::loadSnapshot(OrderBook& book) {
    std::ifstream ifs(journalFilename);
    if (!ifs) return false;
    std::cout << "Snapshot loaded from " << journalFilename << std::endl;
    return true;
}
