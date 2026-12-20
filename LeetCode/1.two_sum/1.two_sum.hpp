#include <vector>

namespace LC1 {

struct Solution
{
    [[nodiscard]] static std::vector<int> twoSum(std::vector<int>& _nums, int _target) noexcept
    {
        for (std::size_t i = 0; i + 1 < _nums.size(); i++) {
            for (std::size_t j = i + 1; j < _nums.size(); j++) {
                if (_nums[i] + _nums[j] == _target) {
                    return {static_cast<int>(i), static_cast<int>(j)};
                }
            }
        }

        return {};
    }
};
} // namespace LC1
