file(GLOB_RECURSE headers CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_library(aoc_common STATIC ${sources})
set(scope PUBLIC)
add_library(aoc::common ALIAS aoc_common)

target_sources(aoc_common ${scope}
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
    FILES ${headers})

target_compile_features(aoc_common ${scope} cxx_std_23)

if(MSVC)
    target_compile_options(aoc_common ${scope} /W4 /utf-8 /EHsc /permissive-)
else()
    target_compile_options(aoc_common ${scope} -Wall -Wextra -Wpedantic -fexceptions)
endif()
