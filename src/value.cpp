#include "value.h"

std::string stringify(const Value& v) {
    return std::visit([](auto&& arg) -> std::string {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            return "bland";
        } else if constexpr (std::is_same_v<T, bool>) {
            return arg ? "true" : "false";
        } else if constexpr (std::is_same_v<T, double>) {
            std::ostringstream oss;
            if (arg == static_cast<long long>(arg)) {
                oss << static_cast<long long>(arg);
            } else {
                oss << arg;
            }
            return oss.str();
        } else if constexpr (std::is_same_v<T, std::string>) {
            return arg;
        } else {
            // shared_ptr<PanangFunction> / shared_ptr<NativeFunction>:
            // full "<recipe name>" / "<native name>" formatting is wired in
            // once those types are completed (Commits 34 and 42).
            return "<function>";
        }
    }, v);
}
