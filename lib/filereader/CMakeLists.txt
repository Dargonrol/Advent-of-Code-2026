set(LIB_NAME "filereader")

add_library(${LIB_NAME} INTERFACE)

target_compile_features(${LIB_NAME} INTERFACE cxx_std_23)

target_include_directories(${LIB_NAME} INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)