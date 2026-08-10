#include "native.h"
#include "errors.h"
#include <chrono>
#include <iostream>

Value nativePlate(std::vector<Value>& args) {
    std::cout << stringify(args[0]) << "\n";
    return Value(std::monostate{});
}

Value nativeClock(std::vector<Value>&) {
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return Value(static_cast<double>(ms) / 1000.0);
}

Value nativeLen(std::vector<Value>& args) {
    if (!std::holds_alternative<std::string>(args[0]))
        throw RuntimeError{0, "len() requires a string."};
    return Value(static_cast<double>(std::get<std::string>(args[0]).size()));
}

Value nativeStr(std::vector<Value>& args) {
    return Value(stringify(args[0]));
}

Value nativeNum(std::vector<Value>& args) {
    if (!std::holds_alternative<std::string>(args[0]))
        throw RuntimeError{0, "num() requires a string."};
    try {
        return Value(std::stod(std::get<std::string>(args[0])));
    } catch (std::invalid_argument&) {
        throw RuntimeError{0, "Cannot convert to number."};
    }
}
