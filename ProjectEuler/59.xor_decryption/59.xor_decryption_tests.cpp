#include "59.xor_decryption.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE59;

TEST_CASE("ProjectEuler 59 - XOR Decryption", "[ProjectEuler][59][bit-manipulation][xor][cryptography][file-io]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=59
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
