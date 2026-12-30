cmake_minimum_required(VERSION 3.16)
project(CourseEquivalencyPlanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(course_eq_core
    src/CourseEquivalency.cpp src/Csv.cpp src/EquivalencyRepository.cpp
    src/SearchService.cpp src/TransferPlan.cpp src/Export.cpp)
target_include_directories(course_eq_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(course_eq src/main.cpp)
target_link_libraries(course_eq PRIVATE course_eq_core)
target_compile_definitions(course_eq PRIVATE COURSE_EQ_DEFAULT_CSV="${CMAKE_CURRENT_SOURCE_DIR}/data/course_equivalencies.csv")

# Swing has no standard-C++ counterpart; build a native Qt desktop GUI when Qt is installed.
option(COURSE_EQ_BUILD_GUI "Build optional Qt desktop GUI if Qt is available" ON)
if(COURSE_EQ_BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Widgets)
    if(Qt6_FOUND)
        add_executable(course_eq_gui gui/main_qt.cpp)
        target_link_libraries(course_eq_gui PRIVATE course_eq_core Qt6::Widgets)
        target_compile_definitions(course_eq_gui PRIVATE COURSE_EQ_DEFAULT_CSV="${CMAKE_CURRENT_SOURCE_DIR}/data/course_equivalencies.csv")
    else()
        message(STATUS "Qt6 Widgets not installed; CLI still builds. Set COURSE_EQ_BUILD_GUI=OFF to silence this.")
    endif()
endif()

enable_testing()
add_executable(course_eq_tests tests/tests.cpp)
target_link_libraries(course_eq_tests PRIVATE course_eq_core)
target_compile_definitions(course_eq_tests PRIVATE TEST_CSV_PATH="${CMAKE_CURRENT_SOURCE_DIR}/data/course_equivalencies.csv")
add_test(NAME course_eq_tests COMMAND course_eq_tests)
