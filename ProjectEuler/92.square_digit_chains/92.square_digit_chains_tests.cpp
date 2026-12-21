#include "92.square_digit_chains.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE92;

TEST_CASE("ProjectEuler 92 - Square Digit Chains", "[ProjectEuler][92][digits][memoization][simulation]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 44 reaches 1; 85 reaches 89

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=92
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
