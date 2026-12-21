#include "137.fibonacci_golden_nuggets.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE137;

TEST_CASE("ProjectEuler 137 - Fibonacci Golden Nuggets", "[ProjectEuler][137][fibonacci][generating-functions][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 10th golden nugget is 74049690

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=137
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
