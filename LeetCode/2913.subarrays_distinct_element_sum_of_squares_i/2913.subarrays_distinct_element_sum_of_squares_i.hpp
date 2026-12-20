#include <unordered_set>
#include <vector>

namespace LC2913 {

struct Solution
{
    [[nodiscard]]
    static int sumCounts(std::vector<int>& _nums)
    {
        int sum = 0;
        for (std::size_t i = 0; i < _nums.size(); i++) {
            std::unordered_set<int> uniques{};
            for (std::size_t j = i; j < _nums.size(); j++) {
                uniques.insert(_nums[j]);
                sum += static_cast<int>(uniques.size() * uniques.size());
            }
        }
        return sum;
    }
};

} // namespace LC2913
