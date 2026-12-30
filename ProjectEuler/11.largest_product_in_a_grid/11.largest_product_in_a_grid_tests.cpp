#include "11.largest_product_in_a_grid.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE11;

TEST_CASE("ProjectEuler 11 - Largest Product in a Grid",
          "[ProjectEuler][11][grid][array][brute-force]")
{
    SECTION("Target problem") { REQUIRE(Solution::solve() == 70600674); }
}
