#include "native_harness/version.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("project metadata is defined")
{
    REQUIRE(native_harness::project_name == "native-harness");
    REQUIRE(native_harness::version == "0.1.0");
}