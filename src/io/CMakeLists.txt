add_library(io CSVReader.cpp MerkelMain.cpp)
target_include_directories(io PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(io PUBLIC core policies infra services)
