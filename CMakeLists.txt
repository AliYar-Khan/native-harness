
cmake_minimum_required(VERSION 3.25)

project(
    native_harness
    VERSION 0.1.0
    DESCRIPTION "Native C++ agent harness"
    LANGUAGES CXX
)

option(DSH_BUILD_TESTS "Build tests" ON)
option(DSH_BUILD_EXAMPLES "Build example plugins" ON)
option(DSH_ENABLE_EXTERNAL_PLUGINS "Enable shared library plugins" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/CompilerOptions.cmake)
include(cmake/Dependencies.cmake)

add_library(nh_api INTERFACE)
add_library(nh::api ALIAS nh_api)

target_include_directories(nh_api INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_library(nh_runtime STATIC
    src/runtime/context.cpp
    src/runtime/service_registry.cpp
    src/runtime/event_bus.cpp
    src/runtime/plugin_manager.cpp
    src/runtime/plugin_loader.cpp
)

add_library(nh::runtime ALIAS nh_runtime)

target_link_libraries(nh_runtime
    PUBLIC nh::api
    PRIVATE spdlog::spdlog
)

add_library(nh_storage STATIC
    src/session/session_store.cpp
    src/session/event_log.cpp
)

target_link_libraries(nh_storage
    PUBLIC nh::api
    PRIVATE SQLite::SQLite3
)

add_library(nh_llm STATIC
    src/llm/llm_client.cpp
    src/llm/deepseek_provider.cpp
)

target_link_libraries(nh_llm
    PUBLIC nh::api
    PRIVATE CURL::libcurl nlohmann_json::nlohmann_json
)

add_executable(nh_cli
    apps/cli/main.cpp
)

set_target_properties(nh_cli PROPERTIES
    OUTPUT_NAME nh
)

target_link_libraries(nh_cli PRIVATE
    nh::runtime
    nh_storage
    nh_llm
    CLI11::CLI11
)

if(NH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(NH_BUILD_EXAMPLES)
    add_subdirectory(plugins/external/example-plugin)
endif()
