#include "9.special_pythagorean_triplet.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE9;

TEST_CASE("ProjectEuler 9 - Special Pythagorean Triplet", "[ProjectEuler][9][pythagorean-triples][math][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 3^2 + 4^2 = 5^2 (9 + 16 = 25)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=9
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
