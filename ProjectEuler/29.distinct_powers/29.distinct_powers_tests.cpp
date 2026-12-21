#include "29.distinct_powers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE29;

TEST_CASE("ProjectEuler 29 - Distinct Powers", "[ProjectEuler][29][math][number-theory][hashing]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 2 <= a, b <= 5 yields 15 distinct terms

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=29
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
