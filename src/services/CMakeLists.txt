add_library(services Wallet.cpp MarketDataAggregator.cpp MarketDataPublisher.cpp)
target_include_directories(services PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(services PUBLIC core)
