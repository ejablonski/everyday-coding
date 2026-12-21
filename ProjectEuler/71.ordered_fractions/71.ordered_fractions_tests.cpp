#include "71.ordered_fractions.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE71;

TEST_CASE("ProjectEuler 71 - Ordered Fractions", "[ProjectEuler][71][fractions][farey-sequence][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: for d <= 8, fraction immediately left of 3/7 is 2/5

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=71
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
