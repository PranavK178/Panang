#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include "value.h"
#include "token.h"
#include "errors.h"

class Environment : public std::enable_shared_from_this<Environment> {
public:
    explicit Environment(std::shared_ptr<Environment> enclosing = nullptr)
        : enclosing(std::move(enclosing)) {}
    void define(const std::string& name, Value v);
    Value get(const Token& name);
    void assign(const Token& name, Value v);
private:
    std::unordered_map<std::string, Value> values;
    std::shared_ptr<Environment> enclosing;
};
