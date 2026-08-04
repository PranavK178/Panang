#pragma once
#include <variant>
#include <string>
#include <memory>
#include <sstream>

struct PanangFunction; // fwd decl, defined fully in Commit 34
struct NativeFunction; // fwd decl, defined fully in Commit 42

using Value = std::variant<
    std::monostate,                    // bland
    bool,
    double,
    std::string,
    std::shared_ptr<PanangFunction>,
    std::shared_ptr<NativeFunction>
>;

inline bool isTruthy(const Value& v) {
    if (std::holds_alternative<std::monostate>(v)) return false;
    if (std::holds_alternative<bool>(v)) return std::get<bool>(v);
    return true;
}

std::string stringify(const Value& v);

