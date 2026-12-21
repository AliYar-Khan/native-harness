add_executable(native-harness-tests
    test_main.cpp
)

target_include_directories(native-harness-tests
    PRIVATE "${PROJECT_SOURCE_DIR}/include"
)

target_link_libraries(native-harness-tests
    PRIVATE Catch2::Catch2WithMain
)

native_harness_set_warnings(native-harness-tests)

include(Catch)
catch_discover_tests(native-harness-tests)