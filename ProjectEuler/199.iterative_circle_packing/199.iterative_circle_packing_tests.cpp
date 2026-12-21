#include "199.iterative_circle_packing.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE199;

TEST_CASE("ProjectEuler 199 - Iterative Circle Packing", "[ProjectEuler][199][geometry][recursion][descartes-circle-theorem]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=199
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0.0);
    }
}
