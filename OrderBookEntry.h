#include <string>
using namespace std;

enum class OrderBookType
{
    bid,
    offer
};

class OrderBookEntry
{

public:
    /* Create a new OrderBookEntry with price set to the sent value */
    OrderBookEntry(double _price, double _amount, string _timestamp, string _product, OrderBookType _orderType);
    double price;
    double amount;
    string timestamp;
    string product;
    OrderBookType orderType;
};
