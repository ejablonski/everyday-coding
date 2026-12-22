#include <cstdint>

namespace PE3 {
struct Solution
{
    [[nodiscard]] static std::uint64_t largest_prime_factor(std::uint64_t _n) noexcept
    {
        if (_n <= 1) {
            return 0;
        }

        std::uint64_t div = 3;

        while (_n > 1) {
            while (_n % div == 0) {
                _n /= div;
            }

            div++;

            if (div * div > _n && _n > 1) {
                return _n;
            }
        }

        return --div;
    }
};
} // namespace PE3
