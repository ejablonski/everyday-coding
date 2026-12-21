#include "113.non_bouncy_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE113;

TEST_CASE("ProjectEuler 113 - Non-bouncy Numbers", "[ProjectEuler][113][combinatorics][dynamic-programming][digits]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 12951 non-bouncy below 10^6; 277032 below 10^10

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=113
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
