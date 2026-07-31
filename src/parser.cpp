#include "parser.h"
#include "errors.h"
#include <variant>

namespace {
Value tokenLiteralToValue(const std::variant<std::monostate, double, std::string>& lit) {
    return std::visit([](auto&& arg) -> Value { return Value(arg); }, lit);
}
}

Parser::Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

const Token& Parser::peek() const {
    return tokens[current];
}

const Token& Parser::previous() const {
    return tokens[current - 1];
}

const Token& Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

const Token& Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw ParseError{peek().line, message};
}

std::unique_ptr<Expr> Parser::literal(Value v) {
    auto e = std::make_unique<LiteralExpr>();
    e->value = std::move(v);
    e->line = previous().line;
    return e;
}

std::unique_ptr<Expr> Parser::primary() {
    if (match({TokenType::FALSE})) return literal(Value(false));
    if (match({TokenType::TRUE}))  return literal(Value(true));
    if (match({TokenType::BLAND})) return literal(Value(std::monostate{}));
    if (match({TokenType::NUMBER, TokenType::STRING}))
        return literal(tokenLiteralToValue(previous().literal));
    if (match({TokenType::IDENTIFIER})) {
        auto e = std::make_unique<VariableExpr>();
        e->name = previous(); e->line = previous().line;
        return e;
    }
    if (match({TokenType::LPAREN})) {
        auto inner = expression();
        consume(TokenType::RPAREN, "Expect ')' after expression.");
        auto e = std::make_unique<GroupingExpr>();
        e->expression = std::move(inner); e->line = previous().line;
        return e;
    }
    throw ParseError{peek().line, "Expect expression."};
}

std::unique_ptr<Expr> Parser::unary() {
    if (match({TokenType::BANG, TokenType::MINUS})) {
        Token op = previous();
        auto right = unary();
        auto e = std::make_unique<UnaryExpr>();
        e->op = op; e->right = std::move(right); e->line = op.line;
        return e;
    }
    return call(); // stubbed to just return primary() until Commit 32
}

std::unique_ptr<Expr> Parser::call() {
    return primary();
}

std::unique_ptr<Expr> Parser::expression() {
    return unary(); // temporary until Commit 13/14 build out the full precedence chain
}

std::unique_ptr<Expr> Parser::parseExpression() {
    return expression();
}
