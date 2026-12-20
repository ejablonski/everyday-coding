#include <vector>

namespace LC1470 {

struct Solution
{
    static std::vector<int> shuffle(std::vector<int>& _nums, int _n)
    {
        std::vector<int> ans{};
        const auto n = static_cast<std::size_t>(_n);
        for (std::size_t i = 0; i < n; i++) {
            ans.push_back(_nums[i]);
            ans.push_back(_nums[n + i]);
        }

        return ans;
    }
};

} // namespace LC1470
