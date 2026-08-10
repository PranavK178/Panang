#include "native.h"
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
