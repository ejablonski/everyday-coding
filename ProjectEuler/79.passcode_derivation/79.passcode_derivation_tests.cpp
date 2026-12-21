#include "79.passcode_derivation.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE79;

TEST_CASE("ProjectEuler 79 - Passcode Derivation", "[ProjectEuler][79][graph][topological-sort][file-io]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=79
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == "");
    }
}
