set(LIB_NAME "benchmark")

add_library(${LIB_NAME} STATIC
    src/Benchmark.cpp
)

target_compile_features(${LIB_NAME} PUBLIC cxx_std_23)

target_include_directories(${LIB_NAME}
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)