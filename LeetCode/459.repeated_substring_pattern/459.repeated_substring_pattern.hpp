#include <algorithm>
#include <ranges>
#include <string>

#if !defined(__cpp_lib_ranges_chunk) && __cpp_lib_ranges_chung <= 202202L
#include <range/v3/view/chunk.hpp>
#endif

namespace LC459 {

struct Solution
{
    [[nodiscard]] static bool repeatedSubstringPattern(std::string _s) noexcept
    {

        for (int i = 1; i < _s.size(); i++) {
            bool ans = true;
            if (_s.size() % i != 0) {
                continue;
            }

            auto pattern = _s | std::views::take(i);
#if !defined(__cpp_lib_ranges_chunk) && __cpp_lib_ranges_chung <= 202202L
            auto chunks = _s | ranges::views::chunk(i);
#else
            auto chunks = _s | std::views::chunk(i);
#endif
            for (const auto chunk : chunks) {
                if (!std::ranges::equal(chunk, pattern)) {
                    ans = false;
                    break;
                }
            }

            if (ans) {
                return true;
            }
        }

        return false;
    }
};

} // namespace LC459
