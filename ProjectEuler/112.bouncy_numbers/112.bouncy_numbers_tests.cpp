#include "112.bouncy_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE112;

TEST_CASE("ProjectEuler 112 - Bouncy Numbers", "[ProjectEuler][112][digits][simulation][counting]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 50% bouncy at 538; 90% bouncy at 21780

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=112
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
