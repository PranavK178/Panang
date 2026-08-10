#include "value.h"
#include "callable.h"
#include "native.h"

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
        } else if constexpr (std::is_same_v<T, std::shared_ptr<PanangFunction>>) {
            return "<recipe " + arg->declaration->name.lexeme + ">";
        } else if constexpr (std::is_same_v<T, std::shared_ptr<NativeFunction>>) {
            return "<native " + arg->name + ">";
        } else {
            return "";
        }
    }, v);
}
