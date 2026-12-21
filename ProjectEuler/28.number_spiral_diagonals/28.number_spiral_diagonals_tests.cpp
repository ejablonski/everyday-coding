#include "28.number_spiral_diagonals.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE28;

TEST_CASE("ProjectEuler 28 - Number Spiral Diagonals", "[ProjectEuler][28][math][grid][sequences]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 5x5 spiral diagonal sum is 101

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=28
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
