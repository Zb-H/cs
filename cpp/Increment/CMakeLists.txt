cmake_minimum_required(VERSION 3.16)

project(Increment LANGUAGES CXX)

add_executable(Increment
    src/main.cpp
    src/increment.cpp
    )

target_include_directories(Increment PRIVATE include)