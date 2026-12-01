cmake_minimum_required(VERSION 3.25)
project(AdventOfCode2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd / IntelliSense

# ---------------------------------------------------------------------------
# Shared library (Day_0). Header-only -> INTERFACE library.
# Anything that links aoc_common gets Day_0 on its include path, the C++23
# requirement and the warning flags.
# ---------------------------------------------------------------------------
add_library(aoc_common INTERFACE)
target_include_directories(aoc_common INTERFACE ${CMAKE_SOURCE_DIR}/Day_0)
target_compile_features(aoc_common INTERFACE cxx_std_23)

if(MSVC) # also true for clang-cl
    target_compile_options(aoc_common INTERFACE /W4 /utf-8 /permissive-)
else()
    target_compile_options(aoc_common INTERFACE -Wall -Wextra -Wpedantic)
endif()

# ---------------------------------------------------------------------------
# aoc_day(<dir>) - builds <dir>/*.cpp into an executable named after <dir>.
# AOC_DAY_DIR is the day's source folder, so input files are found no matter
# where the exe is started from (VS, terminal, WSL).
# ---------------------------------------------------------------------------
function(aoc_day dir)
    file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/${dir}/*.cpp)
    add_executable(${dir} ${sources})
    target_link_libraries(${dir} PRIVATE aoc_common)
    target_compile_definitions(${dir} PRIVATE AOC_DAY_DIR="${CMAKE_SOURCE_DIR}/${dir}/")
endfunction()

# Every Day_N folder (except Day_0) that contains a main.cpp becomes a target.
file(GLOB day_dirs RELATIVE ${CMAKE_SOURCE_DIR} CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Day_*)
foreach(dir IN LISTS day_dirs)
    if(NOT dir STREQUAL "Day_0" AND EXISTS ${CMAKE_SOURCE_DIR}/${dir}/main.cpp)
        aoc_day(${dir})
    endif()
endforeach()
