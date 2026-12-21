#include "191.prize_strings.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE191;

TEST_CASE("ProjectEuler 191 - Prize Strings", "[ProjectEuler][191][dynamic-programming][combinatorics][counting]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 43 prize strings of length 4

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=191
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
