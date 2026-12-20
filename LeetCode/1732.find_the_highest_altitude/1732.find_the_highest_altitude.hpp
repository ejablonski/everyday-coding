#include <vector>

namespace LC1732 {

struct Solution
{
    [[nodiscard]] static int largestAltitude(std::vector<int>& _gain) noexcept
    {
        int highest{0};
        int current{0};

        for (auto const g : _gain) {
            current += g;
            if (current > 0 && current > highest) {
                highest = current;
            }
        }

        return highest;
    }
};

} // namespace LC1732
