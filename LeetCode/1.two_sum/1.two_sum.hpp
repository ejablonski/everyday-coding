#include <vector>

namespace LC1 {

struct Solution
{
    [[nodiscard]] static std::vector<int> twoSum(std::vector<int>& _nums, int _target) noexcept
    {
        for (int i = 0; i <= _nums.size() - 2; i++) {
            for (int j = i + 1; j <= _nums.size() - 1; j++) {
                if (_nums[i] + _nums[j] == _target) {
                    return {i, j};
                }
            }
        }

        return {};
    }
};
} // namespace LC1
