#include "139.pythagorean_tiles.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE139;

TEST_CASE("ProjectEuler 139 - Pythagorean Tiles", "[ProjectEuler][139][geometry][pythagorean-triples][pell-equation]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=139
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
