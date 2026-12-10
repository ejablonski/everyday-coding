#include <cmath>
#include <ranges>
#include <string>

namespace LC686 {

struct Solution
{
    [[nodiscard]] static int repeatedStringMatch(std::string _a, std::string _b) noexcept
    {
        int upper_bound =
            static_cast<int>(std::ceil(
                (std::max(static_cast<float>(_a.size()), static_cast<float>(_b.size())) /
                 std::min(static_cast<float>(_a.size()), static_cast<float>(_b.size()))))) +
            1;
        for (int i{}; i <= upper_bound; i++) {
            auto rep =
                std::views::repeat(_a, i) | std::views::join | std::ranges::to<std::string>();

            if (rep.contains(_b)) {
                return i;
            }
        }

        return -1;
    }
};

} // namespace LC686
