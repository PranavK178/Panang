#include "ast_printer.h"
#include <sstream>

namespace {
std::string literalToString(const Value& v) {
    return std::visit([](auto&& arg) -> std::string {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::monostate>) return "bland";
        else if constexpr (std::is_same_v<T, bool>) return arg ? "true" : "false";
        else if constexpr (std::is_same_v<T, double>) {
            std::ostringstream oss;
            oss << arg;
            return oss.str();
        } else if constexpr (std::is_same_v<T, std::string>) {
            return arg;
        }
        return "";
    }, v);
}
}

std::string AstPrinter::print(Expr* expr) {
    if (auto* e = dynamic_cast<LiteralExpr*>(expr)) {
        return literalToString(e->value);
    }
    if (auto* e = dynamic_cast<VariableExpr*>(expr)) {
        return e->name.lexeme;
    }
    if (auto* e = dynamic_cast<AssignExpr*>(expr)) {
        return "(= " + e->name.lexeme + " " + print(e->value.get()) + ")";
    }
    if (auto* e = dynamic_cast<BinaryExpr*>(expr)) {
        return "(" + e->op.lexeme + " " + print(e->left.get()) + " " + print(e->right.get()) + ")";
    }
    if (auto* e = dynamic_cast<LogicalExpr*>(expr)) {
        return "(" + e->op.lexeme + " " + print(e->left.get()) + " " + print(e->right.get()) + ")";
    }
    if (auto* e = dynamic_cast<UnaryExpr*>(expr)) {
        return "(" + e->op.lexeme + " " + print(e->right.get()) + ")";
    }
    if (auto* e = dynamic_cast<GroupingExpr*>(expr)) {
        return "(group " + print(e->expression.get()) + ")";
    }
    if (auto* e = dynamic_cast<CallExpr*>(expr)) {
        std::string out = "(call " + print(e->callee.get());
        for (auto& arg : e->arguments) out += " " + print(arg.get());
        out += ")";
        return out;
    }
    return "";
}
