#pragma once

#include <cstdint>
#include <string>

namespace PE8 {

struct Solution
{
    [[nodiscard]] static std::uint64_t solve(const std::string _s, std::size_t _n) noexcept
    {
        std::uint64_t largest = 0;

        for (std::size_t i = 0; i < _s.length() - _n - 1; i++) {
            std::uint64_t n = 0;
            std::string s = _s.substr(i, _n);

            for (std::size_t j = 0; j < _n; j++) {
                if (j == 0) {
                    n = static_cast<std::uint64_t>(stoi(std::to_string(s[j])) - 48);
                } else {
                    n *= static_cast<std::uint64_t>(stoi(std::to_string(s[j])) - 48);
                }
            }

            largest = std::max(largest, n);
        };

        return largest;
    }
};
} // namespace PE8
