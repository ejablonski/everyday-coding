#include "32.pandigital_products.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE32;

TEST_CASE("ProjectEuler 32 - Pandigital Products", "[ProjectEuler][32][pandigital][brute-force][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 39 * 186 = 7254 is 1-to-9 pandigital

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=32
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
