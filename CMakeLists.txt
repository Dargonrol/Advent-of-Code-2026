cmake_minimum_required(VERSION 3.25)
project(AoC_2026 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_WARNINGS "Enable compiler warnings" ON)
option(ENABLE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(ENABLE_SANITIZERS "Enable ASAN/UBSAN" OFF)
set(CMAKE_UNITY_BUILD OFF)

if(ENABLE_WARNINGS)
    if(MSVC)
        add_compile_options(/W4)
        if(ENABLE_WARNINGS_AS_ERRORS)
            add_compile_options(/WX)
        endif()
    else()
        add_compile_options(
                -Wall
                -Wextra
                -Wpedantic
                -Wno-unused-parameter
        )
        if(ENABLE_WARNINGS_AS_ERRORS)
            add_compile_options(-Werror)
        endif()
    endif()
endif()

if(UNIX AND NOT APPLE)
    find_program(MOLD_EXECUTABLE NAMES mold)
    if(MOLD_EXECUTABLE)
        add_link_options("-fuse-ld=mold")
        message(STATUS "found mold linker")
    endif()
endif()

# activate compiler cache
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

# activate LTO
include(CheckIPOSupported)
check_ipo_supported(RESULT result OUTPUT error)
if(result)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
else()
    message(STATUS "IPO / LTO not supported: ${error}")
endif()

# include custom lib
add_subdirectory(lib/benchmark)
add_subdirectory(lib/filereader)

# include all CMakeLists.txt in solutions
file(GLOB SUB_CMAKE_LISTS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*/CMakeLists.txt"
)

foreach(cmake_file IN LISTS SUB_CMAKE_LISTS)
    get_filename_component(sub_dir "${cmake_file}" DIRECTORY)
    add_subdirectory("${sub_dir}")
endforeach()