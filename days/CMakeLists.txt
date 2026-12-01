file(GLOB day_dirs RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/day*)

foreach(dir IN LISTS day_dirs)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${dir}/main.cpp OR EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${dir}/src/main.cpp)
        aoc_day(${dir} ${CMAKE_CURRENT_SOURCE_DIR}/${dir})
    endif()
endforeach()
