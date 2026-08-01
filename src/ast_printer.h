#pragma once
#include <string>
#include "ast.h"

class AstPrinter {
public:
    std::string print(Expr* expr); // returns e.g. "(+ 1 (* 2 3))"
};
