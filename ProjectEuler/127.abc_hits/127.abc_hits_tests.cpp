#include "127.abc_hits.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE127;

TEST_CASE("ProjectEuler 127 - abc-hits", "[ProjectEuler][127][number-theory][gcd][radicals]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 31 abc-hits for c < 1000, sum = 12523

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=127
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
