file(GLOB_RECURSE headers CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

# A STATIC library without sources is a CMake error, so stay INTERFACE until src/ has a .cpp.
if(sources)
    add_library(aoc_common STATIC ${sources})
    set(scope PUBLIC)
else()
    add_library(aoc_common INTERFACE)
    set(scope INTERFACE)
endif()
add_library(aoc::common ALIAS aoc_common)

target_sources(aoc_common ${scope}
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
    FILES ${headers})

target_compile_features(aoc_common ${scope} cxx_std_23)

if(MSVC)
    target_compile_options(aoc_common ${scope} /W4 /utf-8 /permissive-)
else()
    target_compile_options(aoc_common ${scope} -Wall -Wextra -Wpedantic)
endif()
