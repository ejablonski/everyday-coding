#include "101.optimum_polynomial.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE101;

TEST_CASE("ProjectEuler 101 - Optimum Polynomial", "[ProjectEuler][101][polynomial][interpolation][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: for u_n = n^3, sum of FITs is 74

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=101
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
