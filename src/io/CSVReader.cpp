#include <iostream>
#include <fstream>
#include "CSVReader.h"

CSVReader::CSVReader()
{
}

std::vector<OrderBookEntry> CSVReader::readCSV(std::string csvFilename)
{
    std::vector<OrderBookEntry> entries;
    std::ifstream csvFile(csvFilename);
    std::string line;

    if (csvFile.is_open())
    {
        std::cout << "File opened" << std::endl;
        while (std::getline(csvFile, line))
        {
            if (line.empty())
                continue;
            try
            {
                std::vector<std::string> tokens = tokenize(line, ',');
                if (tokens.size() != 5) {
                    std::cout << "Bad line: wrong number of tokens" << std::endl;
                    continue;
                }
                // CSV format: timestamp, product, orderType, price, amount
                OrderBookEntry obe = stringsToOBE(
                    tokens[3], // priceString
                    tokens[4], // amountString
                    tokens[0], // timestamp
                    tokens[1], // product
                    OrderBookEntry::stringToOrderBookType(tokens[2]) // orderType
                );
                entries.push_back(obe);
            }
            catch (const std::exception &e)
            {
                std::cerr << "CSVReader: Failed to parse line: " << line << ", error: " << e.what() << std::endl;
                std::cout << "Bad line " << std::endl;
                continue;
            }
        }
    }
    return entries;
}

std::vector<std::string> CSVReader::tokenize(std::string csvLine, char separator)
{
    std::vector<std::string> tokens;
    signed start = 0;
    signed end = csvLine.find(separator);

    while (end != std::string::npos)
    {
        tokens.push_back(csvLine.substr(start, end - start));
        start = end + 1;
        end = csvLine.find(separator, start);
    }

    // Add the last token
    tokens.push_back(csvLine.substr(start));

    return tokens;
}

OrderBookEntry CSVReader::stringsToOBE(std::string priceString, std::string amountString, std::string timestamp, std::string product, OrderBookType orderType, std::string username)
{
    double price, amount;
    try
    {
        price = std::stod(priceString);
        amount = std::stod(amountString);
    }
    catch (const std::exception &e)
    {
        std::cerr << "CSVReader: Failed to open file or parse CSV, error: " << e.what() << std::endl;
        std::cout << "Bad float! " << priceString << std::endl;
        std::cout << "Bad float! " << amountString << std::endl;
        throw;
    }
    OrderBookEntry obe{price, amount, timestamp, product, orderType, username};
    return obe;
}