#include "40.champernownes_constant.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE40;

TEST_CASE("ProjectEuler 40 - Champernowne's Constant", "[ProjectEuler][40][digits][implementation][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: d_12 = 1

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=40
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
