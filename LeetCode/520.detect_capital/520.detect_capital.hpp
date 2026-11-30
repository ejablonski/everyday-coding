#include <algorithm>
#include <cctype>
#include <string>

namespace LC520 {

struct Solution
{
    [[nodiscard]] static bool detectCapitalUse(std::string _word) noexcept
    {
        auto cap_count =
            std::ranges::count_if(_word, [](unsigned char c) { return std::isupper(c); });

        bool allCaps = cap_count == _word.size();
        bool noCaps = cap_count == 0;
        bool invalidCaps = cap_count < _word.size();
        bool firstCap = cap_count == 1 && std::isupper(_word[0]);

        return allCaps || noCaps || !invalidCaps || firstCap;
    }
};

} // namespace LC520
