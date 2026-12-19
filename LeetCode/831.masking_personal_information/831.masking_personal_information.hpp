#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iterator>
#include <string>

namespace LC831 {

struct Solution
{
    [[nodiscard]] static std::string maskPII(std::string _s) noexcept
    {
        if (std::isdigit(_s[0]) != 0 || _s[0] == '+' || _s[0] == '(') {
            std::erase_if(_s, [](unsigned char ch) { return std::isdigit(ch) == 0; });
            auto country_code_size = std::abs(10 - static_cast<int>(_s.size()));

            _s.replace(0, _s.size() - 4, "***-***-");

            if (country_code_size > 0) {
                std::string prefix;
                prefix.resize(static_cast<std::size_t>(country_code_size + 2));
                std::ranges::fill(prefix, '*');
                prefix[0] = '+';
                prefix[prefix.size() - 1] = '-';
                _s.insert(0, prefix);
            }
        } else {
            std::ranges::transform(_s.begin(), _s.end(), _s.begin(), [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
            });

            auto at_idx = std::distance(_s.begin(), std::ranges::find(_s, '@'));
            if (at_idx > 1) {
                _s.replace(1, static_cast<std::size_t>(at_idx - 2), "*****");
            }
        }

        return _s;
    }
};

} // namespace LC831
