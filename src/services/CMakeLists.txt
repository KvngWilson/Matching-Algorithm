add_library(services wallet.cpp market_data.cpp)
target_include_directories(services PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})