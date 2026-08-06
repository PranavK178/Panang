#pragma once
#include <memory>
#include <vector>
#include "token.h"
#include "value.h"

struct LiteralExpr;
struct VariableExpr;
struct AssignExpr;
struct BinaryExpr;
struct LogicalExpr;
struct UnaryExpr;
struct GroupingExpr;
struct CallExpr;

struct ExprVisitor {
    virtual Value visitLiteral(LiteralExpr&) = 0;
    virtual Value visitVariable(VariableExpr&) = 0;
    virtual Value visitAssign(AssignExpr&) = 0;
    virtual Value visitBinary(BinaryExpr&) = 0;
    virtual Value visitLogical(LogicalExpr&) = 0;
    virtual Value visitUnary(UnaryExpr&) = 0;
    virtual Value visitGrouping(GroupingExpr&) = 0;
    virtual Value visitCall(CallExpr&) = 0;
    virtual ~ExprVisitor() = default;
};

struct Expr {
    int line;
    virtual Value accept(ExprVisitor& v) = 0;
    virtual ~Expr() = default;
};

struct LiteralExpr : Expr {
    Value value;
    Value accept(ExprVisitor& v) override { return v.visitLiteral(*this); }
};
struct VariableExpr : Expr {
    Token name;
    Value accept(ExprVisitor& v) override { return v.visitVariable(*this); }
};
struct AssignExpr : Expr {
    Token name; std::unique_ptr<Expr> value;
    Value accept(ExprVisitor& v) override { return v.visitAssign(*this); }
};
struct BinaryExpr : Expr {
    std::unique_ptr<Expr> left; Token op; std::unique_ptr<Expr> right;
    Value accept(ExprVisitor& v) override { return v.visitBinary(*this); }
};
struct LogicalExpr : Expr {
    std::unique_ptr<Expr> left; Token op; std::unique_ptr<Expr> right;
    Value accept(ExprVisitor& v) override { return v.visitLogical(*this); }
};
struct UnaryExpr : Expr {
    Token op; std::unique_ptr<Expr> right;
    Value accept(ExprVisitor& v) override { return v.visitUnary(*this); }
};
struct GroupingExpr : Expr {
    std::unique_ptr<Expr> expression;
    Value accept(ExprVisitor& v) override { return v.visitGrouping(*this); }
};
struct CallExpr : Expr {
    std::unique_ptr<Expr> callee;
    Token paren;
    std::vector<std::unique_ptr<Expr>> arguments;
    Value accept(ExprVisitor& v) override { return v.visitCall(*this); }
};

struct ExpressionStmt;
struct BowlStmt;
struct BlockStmt;
struct IfStmt;
struct WhileStmt;
struct RecipeStmt;
struct ServeStmt;

struct StmtVisitor {
    virtual void visitExpression(ExpressionStmt&) = 0;
    virtual void visitBowl(BowlStmt&) = 0;
    virtual void visitBlock(BlockStmt&) = 0;
    virtual void visitIf(IfStmt&) = 0;
    virtual void visitWhile(WhileStmt&) = 0;
    virtual void visitRecipe(RecipeStmt&) = 0;
    virtual void visitServe(ServeStmt&) = 0;
    virtual ~StmtVisitor() = default;
};

struct Stmt {
    int line;
    virtual void accept(StmtVisitor& v) = 0;
    virtual ~Stmt() = default;
};

struct ExpressionStmt : Stmt {
    std::unique_ptr<Expr> expression;
    void accept(StmtVisitor& v) override { v.visitExpression(*this); }
};
struct BowlStmt : Stmt {
    Token name; std::unique_ptr<Expr> initializer;
    void accept(StmtVisitor& v) override { v.visitBowl(*this); }
};
struct BlockStmt : Stmt {
    std::vector<std::unique_ptr<Stmt>> statements;
    void accept(StmtVisitor& v) override { v.visitBlock(*this); }
};
struct IfStmt : Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> thenBranch;
    std::unique_ptr<Stmt> elseBranch;
    void accept(StmtVisitor& v) override { v.visitIf(*this); }
};
struct WhileStmt : Stmt {
    std::unique_ptr<Expr> condition; std::unique_ptr<Stmt> body;
    void accept(StmtVisitor& v) override { v.visitWhile(*this); }
};
struct RecipeStmt : Stmt {
    Token name;
    std::vector<Token> params;
    std::vector<std::unique_ptr<Stmt>> body;
    void accept(StmtVisitor& v) override { v.visitRecipe(*this); }
};
struct ServeStmt : Stmt {
    Token keyword; std::unique_ptr<Expr> value;
    void accept(StmtVisitor& v) override { v.visitServe(*this); }
};
