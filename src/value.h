// value.h — minimal placeholder, extended fully in Commit 23
#pragma once
#include <variant>
#include <string>
using Value = std::variant<std::monostate, double, bool, std::string>;
