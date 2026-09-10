cmake_minimum_required(VERSION 3.16)
project(MatchingEngine)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(src/core)
add_subdirectory(src/policies)
add_subdirectory(src/infra)
add_subdirectory(src/services)
add_subdirectory(src/io)

add_executable(main main.cpp MerkelMain.cpp Wallet.cpp OrderBook.cpp MatchingEngineCore.cpp MarketDataAggregator.cpp PersistenceModule.cpp)
target_link_libraries(main core policies infra services io)
