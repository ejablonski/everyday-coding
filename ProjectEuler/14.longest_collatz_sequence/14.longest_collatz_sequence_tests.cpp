#include "14.longest_collatz_sequence.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE14;

TEST_CASE("ProjectEuler 14 - Longest Collatz Sequence", "[ProjectEuler][14][collatz][dynamic-programming][memoization]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: starting at 13 gives chain length 10

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=14
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
