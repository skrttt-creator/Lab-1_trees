cmake_minimum_required(VERSION 3.14)
project(lab1_trees LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include src tests)

add_executable(lab1
    src/main.cpp
    src/MenuUI.cpp
    tests/Tests.cpp
)
