#include <vector>

namespace LC3942 {

struct Solution
{
    [[nodiscard]]
    static int minOperations(std::vector<int>& _nums)
    {
        std::size_t n = _nums.size();

        if (n <= 1) {
            return 0;
        }

        int drops = 0;
        int rises = 0;
        int idx0 = -1;

        // Count structural breaks to identify the type of rotated array
        for (std::size_t i = 0; i < n; ++i) {
            if (_nums[i] == 0) {
                idx0 = static_cast<int>(i);
            }
            if (_nums[i] > _nums[(i + 1) % n]) {
                drops++;
            }
            if (_nums[i] < _nums[(i + 1) % n]) {
                rises++;
            }
        }

        const int ni = static_cast<int>(n);
        if (drops == 1) {
            return std::min(idx0, ni - idx0 + 2);
        }

        if (rises == 1) {
            return std::min(ni - idx0, idx0 + 2);
        }

        return -1;
    }
};

} // namespace LC3942
