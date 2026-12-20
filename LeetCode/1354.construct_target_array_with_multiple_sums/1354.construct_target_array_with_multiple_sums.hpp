#include <cstdint>
#include <queue>
#include <vector>

namespace LC1354 {

struct Solution
{
    [[nodiscard]] static bool isPossible(std::vector<int>& _target) noexcept
    {
        std::priority_queue<int> pq{};
        int64_t total_sum = 0;

        for (auto n : _target) {
            total_sum += static_cast<int64_t>(n);
            pq.push(n); // or just pq.push_range(_target) if compiling in C++23
        }

        while (!pq.empty() && pq.top() != 1) {
            auto max_val = static_cast<int64_t>(pq.top());
            pq.pop();
            int64_t rest_sum = total_sum - max_val;

            if (rest_sum == 0) {
                return false;
            }

            if (max_val <= rest_sum) {
                return false;
            }

            if (rest_sum == 1) {
                return true;
            }

            if (max_val % rest_sum == 0) {
                return false;
            }

            auto reminder = max_val % rest_sum;
            total_sum = rest_sum + reminder;
            pq.emplace(static_cast<int>(reminder));
        }

        return true;
    }
};

} // namespace LC1354
