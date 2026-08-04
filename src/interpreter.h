#pragma once
#include <memory>
#include "ast.h"
#include "value.h"
#include "environment.h"

class Interpreter : public ExprVisitor { // StmtVisitor added Commit 28
public:
    Interpreter();
    Value evaluate(Expr* e) { return e->accept(*this); }
    Value visitLiteral(LiteralExpr& e) override { return e.value; }
    Value visitGrouping(GroupingExpr& e) override { return evaluate(e.expression.get()); }
    Value visitUnary(UnaryExpr& e) override;
    Value visitBinary(BinaryExpr& e) override;
    Value visitVariable(VariableExpr& e) override { return Value(std::monostate{}); } // wired Commit 26
    Value visitAssign(AssignExpr& e) override { return Value(std::monostate{}); }     // wired Commit 26
    Value visitLogical(LogicalExpr& e) override { return Value(std::monostate{}); }   // wired later
    Value visitCall(CallExpr& e) override { return Value(std::monostate{}); }         // wired Commit 34
private:
    std::shared_ptr<Environment> globals;
    std::shared_ptr<Environment> environment;
};
