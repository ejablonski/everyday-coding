#include <algorithm>
#include <vector>

namespace LC41 {

struct Solution
{
    [[nodiscard]] static int firstMissingPositive(std::vector<int>& _nums) noexcept
    {
        for (std::size_t i{}; i < _nums.size(); i++) {
            int value = _nums[i];
            while (value >= 1 && value <= std::ssize(_nums) &&
                   _nums[i] != _nums[static_cast<std::size_t>(value - 1)]) {
                std::swap(_nums[i], _nums[static_cast<std::size_t>(value - 1)]);
                value = _nums[i];
            }
        }

        for (std::size_t i{}; i < _nums.size(); i++) {
            if (_nums[i] != static_cast<int>(i + 1)) {
                return static_cast<int>(i + 1);
            }
        }

        return static_cast<int>(_nums.size() + 1);
    }
};

} // namespace LC41
