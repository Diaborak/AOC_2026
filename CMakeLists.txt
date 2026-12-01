cmake_minimum_required(VERSION 3.25)
project(AdventOfCode2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(aoc)

add_subdirectory(common)
add_subdirectory(days)

aoc_day(day_template ${CMAKE_CURRENT_SOURCE_DIR}/template)
