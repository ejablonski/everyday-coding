#include "109.darts.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE109;

TEST_CASE("ProjectEuler 109 - Darts", "[ProjectEuler][109][combinatorics][brute-force][counting]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 11 distinct ways to check out 6

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=109
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
