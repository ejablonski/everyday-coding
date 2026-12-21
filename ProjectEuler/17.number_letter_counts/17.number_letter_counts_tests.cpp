#include "17.number_letter_counts.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE17;

TEST_CASE("ProjectEuler 17 - Number Letter Counts", "[ProjectEuler][17][implementation][string][counting]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 1 to 5 in words uses 19 letters

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=17
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
