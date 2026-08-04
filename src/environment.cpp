#include "environment.h"

void Environment::define(const std::string& name, Value v) {
    values[name] = std::move(v);
}

Value Environment::get(const Token& name) {
    auto it = values.find(name.lexeme);
    if (it != values.end()) return it->second;
    if (enclosing != nullptr) return enclosing->get(name);
    throw RuntimeError{name.line, "Undefined variable '" + name.lexeme + "'."};
}

void Environment::assign(const Token& name, Value v) {
    auto it = values.find(name.lexeme);
    if (it != values.end()) {
        it->second = std::move(v);
        return;
    }
    if (enclosing != nullptr) {
        enclosing->assign(name, std::move(v));
        return;
    }
    throw RuntimeError{name.line, "Undefined variable '" + name.lexeme + "'."};
}
