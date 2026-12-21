#include "107.minimal_network.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE107;

TEST_CASE("ProjectEuler 107 - Minimal Network", "[ProjectEuler][107][graph][minimum-spanning-tree][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 7-vertex sample network saving is 150

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=107
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
