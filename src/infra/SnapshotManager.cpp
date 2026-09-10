// SnapshotManager.cpp
#include "SnapshotManager.h"
#include <fstream>
#include <iostream>

SnapshotManager::SnapshotManager(const std::string &filename)
    : snapshotFilename(filename) {}

SnapshotManager::~SnapshotManager() {}

void SnapshotManager::saveSnapshot(const OrderBook &book)
{
    std::ofstream ofs(snapshotFilename);
    if (!ofs) {
        std::cerr << "SnapshotManager: Failed to open file for snapshot." << std::endl;
        return;
    }
    ofs << "SNAPSHOT\n";
    for (const auto& [price, orders] : book.getPriceLevels()) {
        ofs << price << ':';
        for (const auto& order : orders) {
            ofs << order.orderId << '-' << order.quantity << '-' << order.timestamp << ',';
        }
        ofs << '\n';
    }
    std::cout << "Snapshot saved to " << snapshotFilename << std::endl;
}

bool SnapshotManager::loadSnapshot(OrderBook &book)
{
    std::ifstream ifs(snapshotFilename);
    if (!ifs) {
        std::cerr << "SnapshotManager: Failed to open file for loading snapshot." << std::endl;
        return false;
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (line.find("SNAPSHOT") == 0) continue;
        std::istringstream iss(line);
        std::string price_token;
        std::getline(iss, price_token, ':');
        double price = 0.0;
        try {
            price = std::stod(price_token);
        } catch (...) {
            std::cerr << "SnapshotManager: Invalid price token in snapshot." << std::endl;
            continue;
        }
        std::string orders_token;
        std::getline(iss, orders_token);
        std::istringstream orders_stream(orders_token);
        std::string order_str;
        std::vector<Order> orders;
        while (std::getline(orders_stream, order_str, ',')) {
            if (order_str.empty()) continue;
            std::istringstream order_iss(order_str);
            std::string oid, qty, ts;
            std::getline(order_iss, oid, '-');
            std::getline(order_iss, qty, '-');
            std::getline(order_iss, ts, '-');
            Order order;
            try {
                order.orderId = std::stoull(oid);
                order.quantity = std::stoi(qty);
            } catch (...) {
                std::cerr << "SnapshotManager: Invalid order fields in snapshot." << std::endl;
                continue;
            }
            order.timestamp = ts;
            orders.push_back(order);
        }
        book.setPriceLevel(price, orders);
    }
    std::cout << "Snapshot loaded from " << snapshotFilename << std::endl;
    return true;
}
