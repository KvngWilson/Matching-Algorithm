#include "PersistenceJournal.h"
#include "RecordCodec.h"
#include <filesystem>
#include <fstream>
PersistenceJournal::PersistenceJournal(const std::string& filename):journalFilename(filename) {}
PersistenceJournal::~PersistenceJournal() = default;
void PersistenceJournal::appendEvent(const Event& e) {
    std::ostringstream record; RecordCodec::write(record,e);
    // Refuse appending to a torn final record.
    if(std::filesystem::exists(journalFilename) && std::filesystem::file_size(journalFilename)) {
        std::ifstream previous(journalFilename,std::ios::binary); previous.seekg(-1,std::ios::end);
        if(previous.get()!='\n') throw std::runtime_error("journal has incomplete final record");
    }
    std::ofstream out(journalFilename,std::ios::app|std::ios::binary);
    out<<record.str(); out.close(); if(!out) throw std::runtime_error("journal write failed");
}
std::vector<Event> PersistenceJournal::replayJournal() {
    std::ifstream in(journalFilename,std::ios::binary); if(!in) {if(!std::filesystem::exists(journalFilename)) return {}; throw std::runtime_error("journal open failed");}
    std::vector<Event> result; std::string line;
    while(std::getline(in,line)) { if(in.eof()) throw std::runtime_error("incomplete journal record"); result.push_back(RecordCodec::read(line)); }
    if(in.bad()) throw std::runtime_error("journal read failed");
    return result;
}
