#include "6.sum_square_difference.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE6;

TEST_CASE("ProjectEuler 6 - Sum Square Difference", "[ProjectEuler][6][math][sequences][algebra]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: for first 10 natural numbers, 3025 - 385 = 2640

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=6
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
