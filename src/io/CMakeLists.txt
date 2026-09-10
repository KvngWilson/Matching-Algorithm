add_library(io csv_reader.cpp cli.cpp)
target_include_directories(io PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})