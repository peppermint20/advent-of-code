cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(aoc VERSION 1.0 LANGUAGES CXX)

add_executable(main
        src/main.cpp src/util.cpp src/days.cpp src/scaffold.cpp
        days/day1.cpp
        days/day2.cpp
        days/day3.cpp
        days/day4.cpp
        days/day5.cpp
        days/day6.cpp
        days/day7.cpp
        days/day8.cpp
)

target_include_directories(main PUBLIC include days include/solution thirdparty)
target_compile_definitions(main PRIVATE AOC_ROOT_DIR="${CMAKE_SOURCE_DIR}")
