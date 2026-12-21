#include "53.combinatoric_selections.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE53;

TEST_CASE("ProjectEuler 53 - Combinatoric Selections", "[ProjectEuler][53][combinatorics][binomial-coefficients][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: C(5,3) = 10; first > 10^6 is C(23,10) = 1144066

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=53
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
