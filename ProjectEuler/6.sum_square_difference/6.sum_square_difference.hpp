#pragma once

#include <cstdint>

namespace PE6 {

struct Solution
{
    [[nodiscard]] static std::uint64_t square_of_sum(std::uint64_t _n) noexcept
    {
        std::uint64_t squareOfSums = 0;
        for (std::uint64_t i = 1; i <= _n; i++) {
            squareOfSums += i;
        }
        return squareOfSums *= squareOfSums;
    }

    [[nodiscard]] static std::uint64_t sum_of_squares(std::uint64_t _n) noexcept
    {
        std::uint64_t sumOfSquares = 0;
        for (std::uint64_t i = 1; i <= _n; i++) {
            sumOfSquares += i * i;
        }
        return sumOfSquares;
    }

    [[nodiscard]] static std::uint64_t difference(std::uint64_t _n) noexcept
    {
        return square_of_sum(_n) - sum_of_squares(_n);
    }
};

} // namespace PE6
