#include "233.lattice_points_on_a_circle.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE233;

TEST_CASE("ProjectEuler 233 - Lattice Points on a Circle", "[ProjectEuler][233][number-theory][gaussian-integers][lattice-points]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: f(10000) = 36

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=233
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
