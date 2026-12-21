#include "52.permuted_multiples.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE52;

TEST_CASE("ProjectEuler 52 - Permuted Multiples", "[ProjectEuler][52][digits][permutations][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 125874 and 251748 contain the same digits

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=52
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
