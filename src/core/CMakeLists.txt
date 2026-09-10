add_library(core order.cpp order_book.cpp matching_engine.cpp)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})