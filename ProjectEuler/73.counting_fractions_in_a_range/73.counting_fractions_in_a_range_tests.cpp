#include "73.counting_fractions_in_a_range.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE73;

TEST_CASE("ProjectEuler 73 - Counting Fractions in a Range", "[ProjectEuler][73][fractions][farey-sequence][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: for d <= 8, 3 fractions lie between 1/3 and 1/2

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=73
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
