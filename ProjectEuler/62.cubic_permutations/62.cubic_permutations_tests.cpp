#include "62.cubic_permutations.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE62;

TEST_CASE("ProjectEuler 62 - Cubic Permutations", "[ProjectEuler][62][permutations][hash-table][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 41063625 (345^3) is the smallest cube with 3 cubic permutations

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=62
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
