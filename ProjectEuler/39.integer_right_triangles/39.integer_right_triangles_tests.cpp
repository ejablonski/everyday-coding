#include "39.integer_right_triangles.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE39;

TEST_CASE("ProjectEuler 39 - Integer Right Triangles", "[ProjectEuler][39][geometry][pythagorean-triples][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: p = 120 has 3 solutions {20,48,52}, {24,45,51}, {30,40,50}

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=39
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
