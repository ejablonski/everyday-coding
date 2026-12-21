#include "89.roman_numerals.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE89;

TEST_CASE("ProjectEuler 89 - Roman Numerals", "[ProjectEuler][89][string][roman-numerals][file-io]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=89
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
