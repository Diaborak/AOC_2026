function(aoc_day name dir)
    file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${dir}/*.cpp)
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE aoc::common)
    
    file(GLOB_RECURSE inputs CONFIGURE_DEPENDS ${dir}/*.txt)
    
    target_sources(${name} PRIVATE ${inputs})

    file(GLOB_RECURSE headers CONFIGURE_DEPENDS ${dir}/include/*.h)
    if(headers)
        target_sources(${name} PRIVATE
            FILE_SET HEADERS
            BASE_DIRS ${dir}/include
            FILES ${headers})
    endif()
endfunction()
