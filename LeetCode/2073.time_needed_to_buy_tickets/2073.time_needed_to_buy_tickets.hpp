#include <vector>

namespace LC2073 {

struct Solution
{
    [[nodiscard]]
    static int timeRequiredToBuy(std::vector<int>& _tickets, int _k)
    {
        int time_passed = 0;
        std::size_t idx = 0;
        std::size_t max_idx = _tickets.size() - 1;
        const auto k = static_cast<std::size_t>(_k);

        while (_tickets[k] > 0) {
            if (_tickets[idx] != 0) {
                _tickets[idx]--;
                time_passed++;
            }

            if (idx == max_idx) {
                idx = 0;
            } else {
                idx++;
            }
        }

        return time_passed;
    }
};

} // namespace LC2073
