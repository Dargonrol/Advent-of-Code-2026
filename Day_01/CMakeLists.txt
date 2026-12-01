file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS
        "src/*.cpp"
        "src/*.h"
        "src/*.hpp"
        "src/*.c"
)

add_executable(day01 ${SOURCE_FILES})

target_include_directories(day01 PRIVATE src)

target_compile_definitions(day01 PRIVATE
        SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
        $<$<CONFIG:Debug>:DEBUG_BUILD>
        $<$<CONFIG:Release>:RELEASE_BUILD>
)

set_target_properties(day01 PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/day01"
)