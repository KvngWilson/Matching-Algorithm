add_library(policies MatchingPolicy.cpp MatchingPolicyFactory.cpp PriceTimePolicy.cpp ProRataPolicy.cpp HybridPolicy.cpp)
target_include_directories(policies PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(policies PUBLIC core)
