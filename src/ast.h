#pragma once
#include <memory>
#include <vector>
#include "token.h"
#include "value.h"

struct Expr {
    int line;
    virtual ~Expr() = default;
};

struct LiteralExpr : Expr { Value value; };
struct VariableExpr : Expr { Token name; };
struct AssignExpr : Expr { Token name; std::unique_ptr<Expr> value; };
struct BinaryExpr : Expr { std::unique_ptr<Expr> left; Token op; std::unique_ptr<Expr> right; };
struct LogicalExpr : Expr { std::unique_ptr<Expr> left; Token op; std::unique_ptr<Expr> right; };
struct UnaryExpr : Expr { Token op; std::unique_ptr<Expr> right; };
struct GroupingExpr : Expr { std::unique_ptr<Expr> expression; };
struct CallExpr : Expr {
    std::unique_ptr<Expr> callee;
    Token paren;
    std::vector<std::unique_ptr<Expr>> arguments;
};
