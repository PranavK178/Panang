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

struct Stmt {
    int line;
    virtual ~Stmt() = default;
};

struct ExpressionStmt : Stmt { std::unique_ptr<Expr> expression; };
struct BowlStmt : Stmt { Token name; std::unique_ptr<Expr> initializer; };
struct BlockStmt : Stmt { std::vector<std::unique_ptr<Stmt>> statements; };
struct IfStmt : Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> thenBranch;
    std::unique_ptr<Stmt> elseBranch;
};
struct WhileStmt : Stmt { std::unique_ptr<Expr> condition; std::unique_ptr<Stmt> body; };
struct RecipeStmt : Stmt {
    Token name;
    std::vector<Token> params;
    std::vector<std::unique_ptr<Stmt>> body;
};
struct ServeStmt : Stmt { Token keyword; std::unique_ptr<Expr> value; };
