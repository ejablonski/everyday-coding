#include "15.lattice_paths.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE15;

TEST_CASE("ProjectEuler 15 - Lattice Paths", "[ProjectEuler][15][combinatorics][dynamic-programming][grid]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 2x2 grid has 6 routes

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=15
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
