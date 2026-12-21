#include "173.hollow_square_laminae_i.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE173;

TEST_CASE("ProjectEuler 173 - Hollow Square Laminae I", "[ProjectEuler][173][counting][math][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 41 laminae using up to 100 tiles

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=173
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
