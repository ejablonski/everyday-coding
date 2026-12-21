#include "61.cyclical_figurate_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE61;

TEST_CASE("ProjectEuler 61 - Cyclical Figurate Numbers", "[ProjectEuler][61][figurate-numbers][backtracking][graph]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=61
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
