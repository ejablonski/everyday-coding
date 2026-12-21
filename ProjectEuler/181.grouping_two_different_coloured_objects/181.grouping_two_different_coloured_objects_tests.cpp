#include "181.grouping_two_different_coloured_objects.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE181;

TEST_CASE("ProjectEuler 181 - Grouping Two Different Coloured Objects", "[ProjectEuler][181][dynamic-programming][partitions][combinatorics]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: B=3, W=1 has 7 ways

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=181
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
