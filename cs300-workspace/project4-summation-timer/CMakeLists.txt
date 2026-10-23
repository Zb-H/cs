cmake_minimum_required(VERSION 3.16)
project(project4_summation_timer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(summation_calculator src/OneToNSumCalculator.cpp)
target_include_directories(summation_calculator PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(summation_timer src/main.cpp)
target_link_libraries(summation_timer PRIVATE summation_calculator)

add_executable(summation_tests tests/test_summation.cpp)
target_link_libraries(summation_tests PRIVATE summation_calculator)

enable_testing()
add_test(NAME summation_tests COMMAND summation_tests)
