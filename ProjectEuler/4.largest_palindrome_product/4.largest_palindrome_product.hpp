#pragma once

#include <cstdint>
#include <string>

namespace PE4 {

struct Solution
{
    [[nodiscard]] static bool isPalidrome(int n) noexcept
    {
        std::string pali = std::to_string(n);
        for (std::size_t i = 0; i < pali.size() / 2; ++i) {
            if (pali[i] != pali[pali.size() - 1 - i]) {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] static std::int64_t solve(std::int64_t _n) noexcept
    {
        int num = 0;

        for (int i = 100; i < 1000; ++i) {
            for (int j = 100; j < 1000; ++j) {
                int tmp = i * j;
                if (Solution::isPalidrome(tmp)) {
                    if (tmp > num && tmp <= _n) {
                        num = tmp;
                    }
                }
            }
        }

        return num;
    }
};

} // namespace PE4
