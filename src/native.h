#pragma once
#include <functional>
#include <vector>
#include <string>
#include "value.h"

struct NativeFunction {
    std::string name;
    size_t fixedArity;
    std::function<Value(std::vector<Value>&)> fn;
    size_t arity() const { return fixedArity; }
    Value call(std::vector<Value>& args) { return fn(args); }
};

Value nativePlate(std::vector<Value>& args);
Value nativeClock(std::vector<Value>& args);
Value nativeLen(std::vector<Value>& args);
Value nativeStr(std::vector<Value>& args);
Value nativeNum(std::vector<Value>& args);
