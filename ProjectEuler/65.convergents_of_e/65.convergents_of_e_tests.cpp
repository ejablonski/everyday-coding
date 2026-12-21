#include "65.convergents_of_e.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE65;

TEST_CASE("ProjectEuler 65 - Convergents of $e$", "[ProjectEuler][65][continued-fractions][big-integer][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 10th convergent of e is 1457/536, numerator digit sum = 17

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=65
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
