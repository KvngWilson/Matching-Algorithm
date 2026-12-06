add_library(infra PersistenceJournal.cpp PersistenceModule.cpp SnapshotManager.cpp)
target_include_directories(infra PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(infra PUBLIC core)
