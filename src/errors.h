#pragma once
#include <stdexcept>
#include <string>
#include "value.h"
struct ParseError : std::runtime_error {
    int line; std::string msg;
    ParseError(int l, std::string m) : std::runtime_error(m), line(l), msg(std::move(m)) {}
};

struct RuntimeError : std::runtime_error {
    int line; std::string msg;
    RuntimeError(int l, std::string m) : std::runtime_error(m), line(l), msg(std::move(m)) {}
};

struct ReturnException {
    Value value;
    explicit ReturnException(Value v) : value(std::move(v)) {}
};
