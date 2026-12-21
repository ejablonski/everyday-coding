#include "38.pandigital_multiples.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE38;

TEST_CASE("ProjectEuler 38 - Pandigital Multiples", "[ProjectEuler][38][pandigital][digits][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 192 with (1,2,3) gives 192384576; 9 with (1..5) gives 918273645

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=38
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
