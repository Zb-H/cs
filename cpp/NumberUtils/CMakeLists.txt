cmake_minimum_required(VERSION 3.16)

project(NumberUtils LANGUAGES CXX)

add_executable(NumberUtils
    src/main.cpp
    src/numberUtils.cpp
    )

target_include_directories(NumberUtils PRIVATE include)

# gtest (bundled source, so it builds with whichever compiler this machine has)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../Libraries/gtest ${CMAKE_BINARY_DIR}/gtest EXCLUDE_FROM_ALL)
enable_testing()

add_executable(NumberUtilsTests
    tests/numberUtilsTests.cpp
    src/numberUtils.cpp
)

target_include_directories(NumberUtilsTests PRIVATE include)

target_link_libraries(NumberUtilsTests PRIVATE GTest::gtest_main)

include(GoogleTest)

gtest_discover_tests(NumberUtilsTests)