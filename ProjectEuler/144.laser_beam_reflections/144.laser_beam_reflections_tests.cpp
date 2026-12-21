#include "144.laser_beam_reflections.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE144;

TEST_CASE("ProjectEuler 144 - Laser Beam Reflections", "[ProjectEuler][144][geometry][physics][simulation]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: first reflection at (1.4, -9.6)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=144
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
