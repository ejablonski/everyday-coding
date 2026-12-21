#include "83.path_sum_four_ways.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE83;

TEST_CASE("ProjectEuler 83 - Path Sum: Four Ways", "[ProjectEuler][83][graph][dijkstra][shortest-path][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 5x5 sample matrix minimal path sum is 2297

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=83
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
