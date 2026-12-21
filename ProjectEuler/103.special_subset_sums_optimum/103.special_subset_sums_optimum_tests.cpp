#include "103.special_subset_sums_optimum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE103;

TEST_CASE("ProjectEuler 103 - Special Subset Sums: Optimum", "[ProjectEuler][103][subsets][search][combinatorics]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: optimum set for n = 5 is {6,9,11,12,13}

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=103
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == "");
    }
}
