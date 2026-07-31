#pragma once
#include <stdexcept>
#include <string>
struct ParseError : std::runtime_error {
    int line; std::string msg;
    ParseError(int l, std::string m) : std::runtime_error(m), line(l), msg(std::move(m)) {}
};
