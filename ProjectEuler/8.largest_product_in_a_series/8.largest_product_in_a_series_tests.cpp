#include "8.largest_product_in_a_series.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE8;

TEST_CASE("ProjectEuler 8 - Largest Product in a Series", "[ProjectEuler][8][sliding-window][digits][string]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: four adjacent digits with greatest product is 9 * 9 * 8 * 9 = 5832

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=8
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
