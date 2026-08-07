#pragma once
#include <vector>
#include "value.h"
#include "environment.h"
#include "ast.h"

struct PanangFunction {
    RecipeStmt* declaration;                 // non-owning; AST outlives execution
    std::shared_ptr<Environment> closure;    // wired fully in Commit 36
    Value call(class Interpreter& interp, std::vector<Value>& args);
    size_t arity() const { return declaration->params.size(); }
};
