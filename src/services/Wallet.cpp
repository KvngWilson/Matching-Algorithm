#include "Wallet.h"
#include <cmath>
#include <stdexcept>
Wallet::Wallet() = default;
void Wallet::insertCurrency(std::string type,double amount) {
    if(type.empty() || !std::isfinite(amount) || amount<0) throw std::invalid_argument("invalid balance amount");
    auto total=currencies[type]+amount; if(!std::isfinite(total)) throw std::overflow_error("balance overflow"); currencies[type]=total;
}
bool Wallet::containsCurrency(std::string type,double amount) {
    auto it=currencies.find(type); return std::isfinite(amount)&&amount>=0&&it!=currencies.end()&&it->second>=amount;
}
bool Wallet::removeCurrency(std::string type,double amount) {if(!containsCurrency(type,amount)) return false; currencies[type]-=amount;return true;}
bool Wallet::canFulfillOrder(Order o) {
    auto slash=o.product.find('/'); if(slash==std::string::npos || !slash || slash+1==o.product.size() || o.product.find('/',slash+1)!=std::string::npos) return false;
    auto qty=static_cast<double>(o.amount)/UNIT_SCALE; auto price=static_cast<double>(o.price)/UNIT_SCALE;
    if(o.type==OrderBookType::ask) return containsCurrency(o.product.substr(0,slash),qty);
    if(o.type==OrderBookType::bid) return containsCurrency(o.product.substr(slash+1),qty*price);
    return false;
}
void Wallet::processSale(Order&) {throw std::logic_error("settlement not implemented; use a reserved-funds ledger");}
std::string Wallet::toString() {std::string result;for(const auto& entry:currencies) result+=entry.first+" : "+std::to_string(entry.second)+"\n";return result;}
std::ostream& operator<<(std::ostream& os,Wallet& wallet) {return os<<wallet.toString();}
