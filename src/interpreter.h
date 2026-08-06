#pragma once
#include <memory>
#include "ast.h"
#include "value.h"
#include "environment.h"

class Interpreter : public ExprVisitor, public StmtVisitor {
public:
    Interpreter();
    Value evaluate(Expr* e) { return e->accept(*this); }
    void execute(Stmt* s) { s->accept(*this); }
    void executeBlock(std::vector<std::unique_ptr<Stmt>>& stmts, std::shared_ptr<Environment> newEnv);

    Value visitLiteral(LiteralExpr& e) override { return e.value; }
    Value visitGrouping(GroupingExpr& e) override { return evaluate(e.expression.get()); }
    Value visitUnary(UnaryExpr& e) override;
    Value visitBinary(BinaryExpr& e) override;
    Value visitVariable(VariableExpr& e) override;
    Value visitAssign(AssignExpr& e) override;
    Value visitLogical(LogicalExpr& e) override { return Value(std::monostate{}); }   // wired later
    Value visitCall(CallExpr& e) override { return Value(std::monostate{}); }         // wired Commit 34

    void visitExpression(ExpressionStmt& s) override;
    void visitBowl(BowlStmt& s) override;
    void visitBlock(BlockStmt& s) override;
    void visitIf(IfStmt& s) override {}          // wired Commit 30
    void visitWhile(WhileStmt& s) override {}    // wired Commit 30
    void visitRecipe(RecipeStmt& s) override {}  // wired Commit 36
    void visitServe(ServeStmt& s) override {}    // wired Commit 35
private:
    std::shared_ptr<Environment> globals;
    std::shared_ptr<Environment> environment;
};
