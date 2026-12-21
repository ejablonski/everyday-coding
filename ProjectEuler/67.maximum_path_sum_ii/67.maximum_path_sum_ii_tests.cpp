#include "67.maximum_path_sum_ii.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE67;

TEST_CASE("ProjectEuler 67 - Maximum Path Sum II", "[ProjectEuler][67][dynamic-programming][triangle][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 4-row sample triangle has maximum total 23

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=67
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
