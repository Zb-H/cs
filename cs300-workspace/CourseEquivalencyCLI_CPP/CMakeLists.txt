cmake_minimum_required(VERSION 3.16)
project(CourseEquivalencyCLI VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(course_equivalency
    src/Course.cpp
    src/CourseEquivalency.cpp
    src/CsvEquivalencyReader.cpp
    src/EquivalencySearchEngine.cpp
    src/ResultExporter.cpp
    src/TextUtil.cpp
)
target_include_directories(course_equivalency PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(CourseEquivalencyCLI src/main.cpp)
target_link_libraries(CourseEquivalencyCLI PRIVATE course_equivalency)

# The executable can load CSV files when launched from the build directory.
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/data" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

enable_testing()
add_executable(course_equivalency_tests tests/tests.cpp)
target_link_libraries(course_equivalency_tests PRIVATE course_equivalency)
target_compile_definitions(course_equivalency_tests PRIVATE
    COURSE_EQUIV_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME course_equivalency_tests COMMAND course_equivalency_tests)
