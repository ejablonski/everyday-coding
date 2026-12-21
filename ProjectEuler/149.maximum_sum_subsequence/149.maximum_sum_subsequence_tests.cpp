#include "149.maximum_sum_subsequence.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE149;

TEST_CASE("ProjectEuler 149 - Maximum-sum Subsequence", "[ProjectEuler][149][array][dynamic-programming][kadane]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 4x4 example max sum is 16

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=149
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
