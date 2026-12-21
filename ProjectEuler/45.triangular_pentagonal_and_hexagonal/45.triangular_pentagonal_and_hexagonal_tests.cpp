#include "45.triangular_pentagonal_and_hexagonal.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE45;

TEST_CASE("ProjectEuler 45 - Triangular, Pentagonal, and Hexagonal", "[ProjectEuler][45][math][figurate-numbers][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: T_285 = P_165 = H_143 = 40755

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=45
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
