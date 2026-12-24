#pragma once

namespace PE5 {

struct Solution
{
    [[nodiscard]] static int solve() noexcept
    {
        int n = 0;
        bool found = false;

        while (!found) {
            found = true;
            n++;

            for (int i = 1; i <= 20; i++) {
                if (n % i != 0) {
                    found = false;
                }
            }
        }

        return n;
    }
};

} // namespace PE5
