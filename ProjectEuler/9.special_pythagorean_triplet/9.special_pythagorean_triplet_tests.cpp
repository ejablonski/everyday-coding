#include "9.special_pythagorean_triplet.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE9;

TEST_CASE("ProjectEuler 9 - Special Pythagorean Triplet",
          "[ProjectEuler][9][pythagorean-triples][math][brute-force]")
{
    SECTION("Target problem") { REQUIRE(31875000 == Solution::solve(1000)); }
}
