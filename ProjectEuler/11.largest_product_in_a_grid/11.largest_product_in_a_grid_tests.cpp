#include "11.largest_product_in_a_grid.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE11;

TEST_CASE("ProjectEuler 11 - Largest Product in a Grid", "[ProjectEuler][11][grid][array][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example diagonal: 26 * 63 * 78 * 14 == 1788696

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=11
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
