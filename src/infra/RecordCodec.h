#pragma once
#include "Event.h"
#include <charconv>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace RecordCodec {
inline uint64_t number(std::istream& in) {
    std::string s; if(!(in>>s)) throw std::runtime_error("missing number");
    uint64_t value{}; auto r=std::from_chars(s.data(),s.data()+s.size(),value);
    if(r.ec!=std::errc{} || r.ptr!=s.data()+s.size()) throw std::runtime_error("invalid number");
    return value;
}
inline std::string field(std::istream& in) {
    in>>std::ws; if(in.peek()!='"') throw std::runtime_error("missing quoted field");
    std::string s; if(!(in>>std::quoted(s))) throw std::runtime_error("invalid quoted field"); return s;
}
inline void end(std::istream& in) { in>>std::ws; if(!in.eof()) throw std::runtime_error("trailing record fields"); }
inline void checkField(const std::string& s) { if(s.find_first_of("\r\n")!=std::string::npos) throw std::invalid_argument("newline in record"); }
inline bool valid(const Event& e) {
    if(!e.orderId || e.product.empty()) return false;
    if(e.type==EventType::CancelOrder) return !e.price && !e.quantity && (e.side==OrderBookType::unknown || validSide(e.side));
    return e.type==EventType::NewOrder && e.price && e.quantity && e.quantity<=MAX_ORDER_QUANTITY && validSide(e.side);
}
inline void write(std::ostream& out,const Event& e) {
    if(!valid(e)) throw std::invalid_argument("invalid command record");
    checkField(e.product);checkField(e.timestamp);checkField(e.username);
    out<<"E1 "<<static_cast<int>(e.type)<<' '<<e.orderId<<' '<<e.price<<' '<<e.quantity<<' '<<static_cast<int>(e.side)<<' '
       <<std::quoted(e.product)<<' '<<std::quoted(e.timestamp)<<' '<<std::quoted(e.username)<<'\n';
}
inline Event read(const std::string& line) {
    std::istringstream in(line); std::string version; in>>version; if(version!="E1") throw std::runtime_error("unsupported record version");
    auto type=number(in); auto id=number(in); auto price=number(in); auto qty=number(in); auto side=number(in);
    if(type>static_cast<unsigned>(EventType::BookUpdate)||side>static_cast<unsigned>(OrderBookType::unknown)) throw std::runtime_error("invalid enum");
    Event e{static_cast<EventType>(type),id,price,qty,field(in),field(in),static_cast<OrderBookType>(side),field(in)};
    end(in); if(!valid(e)) throw std::runtime_error("invalid command record"); return e;
}
}
