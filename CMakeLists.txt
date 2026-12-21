cmake_minimum_required(VERSION 3.25)

project(native-harness
    VERSION 0.1.0
    DESCRIPTION "A native C++ security assessment harness"
    LANGUAGES CXX
)

option(NATIVE_HARNESS_BUILD_TESTS "Build the test suite" ON)
option(NATIVE_HARNESS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Dependencies)

add_executable(native-harness
    src/main.cpp
)
add_executable(native_harness::app ALIAS native-harness)

target_include_directories(native-harness
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(native-harness PRIVATE spdlog::spdlog)
target_compile_definitions(native-harness
    PRIVATE NATIVE_HARNESS_VERSION="${PROJECT_VERSION}"
)
native_harness_set_warnings(native-harness)

if(NATIVE_HARNESS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()