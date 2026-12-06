find_package(Threads REQUIRED)
add_library(core Order.cpp OrderBook.cpp MatchingEngine.cpp OrderIntake.cpp)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(core PUBLIC Threads::Threads)
