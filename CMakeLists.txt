cmake_minimum_required(VERSION 3.10)
project(PersonalFinanceTracker)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SQLite3
find_package(SQLite3 REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${SQLite3_INCLUDE_DIRS})

# Source files for the main application
set(FINANCE_SOURCES
    src/FinanceTracker.cpp
    src/DatabaseManager.cpp
    src/main.cpp
)

# Create executable
add_executable(finance_tracker ${FINANCE_SOURCES})

# Link SQLite3
target_link_libraries(finance_tracker ${SQLite3_LIBRARIES})

# Optional: Build tests if Google Test is available
find_package(GTest QUIET)
if(GTEST_FOUND)
    enable_testing()
    
    # Test sources (excluding main.cpp)
    set(TEST_SOURCES
        src/FinanceTracker.cpp
        src/DatabaseManager.cpp
        tests/test_finance_tracker.cpp
    )
    
    add_executable(test_finance_tracker ${TEST_SOURCES})
    target_link_libraries(test_finance_tracker 
        ${SQLite3_LIBRARIES}
        GTest::GTest 
        GTest::Main
        pthread
    )
    
    add_test(NAME FinanceTrackerTests COMMAND test_finance_tracker)
    
    message(STATUS "Tests enabled - Google Test found")
else()
    message(STATUS "Tests disabled - Google Test not found")
endif()

# Print build information
message(STATUS "Building PersonalFinanceTracker")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "SQLite3 found: ${SQLite3_FOUND}")