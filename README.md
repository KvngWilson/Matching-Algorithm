# C++ OOP Order Book Project

**Author:** Wilson

## Overview
This project implements a simple order book system using C++ and Object-Oriented Programming principles. It reads order data from a CSV file, processes buy and sell orders, matches asks to bids, and provides market statistics such as high/low prices and trading volume.

## Features
- CSV file parsing for order data
- Order book management (insertion, matching, querying)
- Market statistics (24H high/low, volume)
- Wallet management
- Command-line interface for interaction

## File Structure
- `main.cpp`: Entry point for the application
- `MerkelMain.cpp` / `MerkelMain.h`: Main application logic and user interface
- `OrderBook.cpp` / `OrderBook.h`: Order book management and market analysis
- `OrderBookEntry.cpp` / `OrderBookEntry.h`: Represents individual orders
- `CSVReader.cpp` / `CSVReader.h`: CSV file parsing utility
- `Wallet.cpp` / `Wallet.h`: User wallet and balance management
- `2020317.csv`: Sample order data

## How to Build
1. Ensure you have a C++ compiler (e.g., g++) installed.
2. Compile all source files:
   ```bash
   g++ main.cpp MerkelMain.cpp OrderBook.cpp Wallet.cpp CSVReader.cpp OrderBookEntry.cpp
   ```
3. Run the executable:
   ```bash
   ./a.out
   ```

## Usage
- The program loads orders from the CSV file and allows users to interact with the order book via a menu-driven interface.
- Users can view market stats, place orders, and check their wallet.

## Requirements
- C++11 or later
- Standard C++ libraries

## License
This project is licensed under a semi-permissive license. You may use, modify, and merge the code for personal, academic, or non-commercial purposes with attribution. Commercial use and redistribution require explicit permission from the copyright holder.
