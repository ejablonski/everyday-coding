#pragma once

#include <cstdint>

namespace PE9 {

struct Solution
{
    [[nodiscard]] static size_t solve(size_t _n) noexcept
    {
        size_t a = 0;
        size_t b = 0;
        size_t c = 0;
        size_t ret = 0;
        bool found = false;

        for (a = 1; a < _n / 3; a++) {
            for (b = a; b < _n / 2; b++) {
                c = _n - a - b;

                if ((a * a) + (b * b) == c * c) {
                    ret = a * b * c;
                    found = true;
                    break;
                }
            }

            if (found) {
                break;
            }
        }

        return ret;
    }
};

} // namespace PE9
