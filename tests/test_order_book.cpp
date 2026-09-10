// test_order_book.cpp
// Unit test for OrderBook add, match, cancel, query
#include "../src/core/OrderBook.h"
#include <cassert>
#include <iostream>

int main() {
    OrderBook book;
    // Add orders
    Order o1(1, 100.0, 10, "2026-03-17 10:00:00", "BTCUSD", OrderBookType::bid);
    Order o2(2, 100.0, 20, "2026-03-17 10:01:00", "BTCUSD", OrderBookType::bid);
    book.insertOrder(o1);
    book.insertOrder(o2);
    // Query: findOrder
    assert(book.findOrder(1) != nullptr);
    assert(book.findOrder(2) != nullptr);
    // Cancel
    book.removeOrder(1);
    assert(book.findOrder(1) == nullptr);
    assert(book.findOrder(2) != nullptr);
    // Best bid
    OrderNode* best = book.bestBid();
    assert(best != nullptr && best->order.id == 2);
    std::cout << "OrderBook unit test PASSED." << std::endl;
    return 0;
}
