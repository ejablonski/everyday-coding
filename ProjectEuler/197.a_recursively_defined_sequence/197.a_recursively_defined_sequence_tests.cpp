#include "197.a_recursively_defined_sequence.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE197;

TEST_CASE("ProjectEuler 197 - A Recursively Defined Sequence", "[ProjectEuler][197][sequences][floating-point][cycle-detection]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: u_0 = -1, floor gives rapid oscillation

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=197
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0.0);
    }
}
