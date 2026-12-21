#include "43.sub_string_divisibility.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE43;

TEST_CASE("ProjectEuler 43 - Sub-string Divisibility", "[ProjectEuler][43][pandigital][permutations][divisibility]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 1406357289 satisfies all 3-digit divisibility rules

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=43
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
