#include "48.self_powers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE48;

TEST_CASE("ProjectEuler 48 - Self Powers", "[ProjectEuler][48][modular-arithmetic][exponentiation][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 1^1 + 2^2 + ... + 10^10 = 10405071317

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=48
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
