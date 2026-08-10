#include "interpreter.h"
#include "errors.h"

Interpreter::Interpreter() {
    globals = std::make_shared<Environment>();
    environment = globals;

    auto plateFn = std::make_shared<NativeFunction>();
    plateFn->name = "plate"; plateFn->fixedArity = 1; plateFn->fn = nativePlate;
    globals->define("plate", Value(plateFn));

    auto clockFn = std::make_shared<NativeFunction>();
    clockFn->name = "clock"; clockFn->fixedArity = 0; clockFn->fn = nativeClock;
    globals->define("clock", Value(clockFn));

    auto lenFn = std::make_shared<NativeFunction>();
    lenFn->name = "len"; lenFn->fixedArity = 1; lenFn->fn = nativeLen;
    globals->define("len", Value(lenFn));

    auto strFn = std::make_shared<NativeFunction>();
    strFn->name = "str"; strFn->fixedArity = 1; strFn->fn = nativeStr;
    globals->define("str", Value(strFn));

    auto numFn = std::make_shared<NativeFunction>();
    numFn->name = "num"; numFn->fixedArity = 1; numFn->fn = nativeNum;
    globals->define("num", Value(numFn));
}

void Interpreter::executeBlock(std::vector<std::unique_ptr<Stmt>>& stmts,
                                std::shared_ptr<Environment> newEnv) {
    auto previous = environment;
    try {
        environment = newEnv;
        for (auto& s : stmts) execute(s.get());
    } catch (...) {
        environment = previous;
        throw;
    }
    environment = previous;
}

void Interpreter::visitBlock(BlockStmt& s) {
    executeBlock(s.statements, std::make_shared<Environment>(environment));
}

Value PanangFunction::call(Interpreter& interp, std::vector<Value>& args) {
    auto callEnv = std::make_shared<Environment>(closure);
    for (size_t i = 0; i < declaration->params.size(); i++)
        callEnv->define(declaration->params[i].lexeme, args[i]);
    try {
        interp.executeBlock(declaration->body, callEnv);
    } catch (ReturnException& r) {
        return r.value;
    }
    return Value(std::monostate{}); // no serve statement was hit — implicit bland return
}

Value Interpreter::visitCall(CallExpr& e) {
    Value callee = evaluate(e.callee.get());
    bool isPanang = std::holds_alternative<std::shared_ptr<PanangFunction>>(callee);
    bool isNative = std::holds_alternative<std::shared_ptr<NativeFunction>>(callee);
    if (!isPanang && !isNative)
        throw RuntimeError{e.paren.line, "Can only call functions."};

    std::vector<Value> args;
    for (auto& a : e.arguments) args.push_back(evaluate(a.get()));

    size_t fnArity = isPanang ? std::get<std::shared_ptr<PanangFunction>>(callee)->arity()
                               : std::get<std::shared_ptr<NativeFunction>>(callee)->arity();
    if (args.size() != fnArity)
        throw RuntimeError{e.paren.line, "Expected " + std::to_string(fnArity) +
                                          " arguments but got " + std::to_string(args.size()) + "."};

    if (isPanang) return std::get<std::shared_ptr<PanangFunction>>(callee)->call(*this, args);
    return std::get<std::shared_ptr<NativeFunction>>(callee)->call(args);
}

void Interpreter::visitRecipe(RecipeStmt& s) {
    auto fn = std::make_shared<PanangFunction>();
    fn->declaration = &s;
    fn->closure = environment;
    environment->define(s.name.lexeme, Value(fn));
}

void Interpreter::visitServe(ServeStmt& s) {
    Value v = s.value ? evaluate(s.value.get()) : Value(std::monostate{});
    throw ReturnException(v);
}

void Interpreter::visitIf(IfStmt& s) {
    if (isTruthy(evaluate(s.condition.get()))) execute(s.thenBranch.get());
    else if (s.elseBranch) execute(s.elseBranch.get());
}

void Interpreter::visitWhile(WhileStmt& s) {
    while (isTruthy(evaluate(s.condition.get()))) execute(s.body.get());
}

void Interpreter::visitExpression(ExpressionStmt& s) {
    evaluate(s.expression.get());
}

void Interpreter::visitBowl(BowlStmt& s) {
    Value v = s.initializer ? evaluate(s.initializer.get()) : Value(std::monostate{});
    environment->define(s.name.lexeme, v);
}

Value Interpreter::visitVariable(VariableExpr& e) {
    return environment->get(e.name);
}

Value Interpreter::visitAssign(AssignExpr& e) {
    Value v = evaluate(e.value.get());
    environment->assign(e.name, v);
    return v;
}

Value Interpreter::visitUnary(UnaryExpr& e) {
    Value right = evaluate(e.right.get());
    switch (e.op.type) {
        case TokenType::MINUS:
            if (!std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operand must be a number."};
            return -std::get<double>(right);
        case TokenType::BANG:
            return !isTruthy(right);
        default:
            throw RuntimeError{e.op.line, "Unknown unary operator."};
    }
}

namespace {
bool valuesEqual(const Value& a, const Value& b) {
    return a == b;
}
}

Value Interpreter::visitBinary(BinaryExpr& e) {
    Value left = evaluate(e.left.get());
    Value right = evaluate(e.right.get());
    switch (e.op.type) {
        case TokenType::PLUS:
            if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
                return std::get<double>(left) + std::get<double>(right);
            if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right))
                return std::get<std::string>(left) + std::get<std::string>(right);
            throw RuntimeError{e.op.line, "Operands must be two numbers or two strings."};
        case TokenType::MINUS:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) - std::get<double>(right);
        case TokenType::STAR:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) * std::get<double>(right);
        case TokenType::SLASH:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) / std::get<double>(right);
        case TokenType::GREATER:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) > std::get<double>(right);
        case TokenType::GREATER_EQUAL:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) >= std::get<double>(right);
        case TokenType::LESS:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) < std::get<double>(right);
        case TokenType::LESS_EQUAL:
            if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
                throw RuntimeError{e.op.line, "Operands must be numbers."};
            return std::get<double>(left) <= std::get<double>(right);
        case TokenType::EQUAL_EQUAL:
            return valuesEqual(left, right);
        case TokenType::BANG_EQUAL:
            return !valuesEqual(left, right);
        default:
            throw RuntimeError{e.op.line, "Unknown binary operator."};
    }
}
