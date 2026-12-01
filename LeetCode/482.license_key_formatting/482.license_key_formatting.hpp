#include <algorithm>
#include <cctype>
#include <ranges>
#include <string>

namespace LC482 {

struct Solution
{
    [[nodiscard]] static std::string licenseKeyFormatting(std::string _s, int _k) noexcept
    {
        std::string result;
        result.reserve(_s.size() + (_s.size() / static_cast<std::size_t>(_k)));

        int group_len = 0;
        for (auto const c : _s | std::views::reverse) {
            if (c == '-') {
                continue;
            }

            if (group_len == _k) {
                result.push_back('-');
                group_len = 0;
            }

            result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
            group_len++;
        }

        std::ranges::reverse(result);
        return result;
    }
};

} // namespace LC482
