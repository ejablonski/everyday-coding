#include <algorithm>
#include <vector>

namespace LC41 {

struct Solution
{
    [[nodiscard]] static int firstMissingPositive(std::vector<int>& _nums) noexcept
    {
        for (int i{}; i < std::ssize(_nums); i++) {
            int value = _nums[i];
            while (value >= 1 && value <= std::ssize(_nums) && _nums[i] != _nums[value - 1]) {
                std::swap(_nums[i], _nums[value - 1]);
                value = _nums[i];
            }
        }

        for (int i{}; i < std::ssize(_nums); i++) {
            if (_nums[i] != i + 1) {
                return i + 1;
            }
        }

        return static_cast<int>(_nums.size() + 1);
    }
};

} // namespace LC41
