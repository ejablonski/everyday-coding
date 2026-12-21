#include "163.cross_hatched_triangles.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE163;

TEST_CASE("ProjectEuler 163 - Cross-hatched Triangles", "[ProjectEuler][163][geometry][counting][combinatorics]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: T(1) = 16 and T(2) = 104

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=163
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
