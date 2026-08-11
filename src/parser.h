#pragma once
#include <vector>
#include "token.h"
#include "ast.h"

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    std::unique_ptr<Expr> parseExpression(); // temporary entry point for this commit only
    std::vector<std::unique_ptr<Stmt>> parse();
    bool atEnd() const { return isAtEnd(); }
private:
    std::vector<Token> tokens;
    int current = 0;
    bool isAtEnd() const;
    const Token& peek() const;
    const Token& previous() const;
    const Token& advance();
    bool check(TokenType type) const;
    bool match(std::initializer_list<TokenType> types);
    const Token& consume(TokenType type, const std::string& message);
    void synchronize();

    std::unique_ptr<Expr> literal(Value v);
    std::unique_ptr<Expr> primary();
    std::unique_ptr<Expr> unary();
    std::unique_ptr<Expr> call();
    std::unique_ptr<Expr> factor();
    std::unique_ptr<Expr> term();
    std::unique_ptr<Expr> comparison();
    std::unique_ptr<Expr> equality();
    std::unique_ptr<Expr> logicAnd();
    std::unique_ptr<Expr> logicOr();
    std::unique_ptr<Expr> assignment();
    std::unique_ptr<Expr> expression();

    std::unique_ptr<Stmt> exprStatement();
    std::unique_ptr<Stmt> bowlDeclaration();
    std::unique_ptr<Stmt> block();
    std::unique_ptr<Stmt> ifStatement();
    std::unique_ptr<Stmt> whileStatement();
    std::unique_ptr<Stmt> forStatement();
    std::unique_ptr<Stmt> serveStatement();
    std::unique_ptr<Stmt> statement();
    std::unique_ptr<Stmt> recipeDeclaration();
    std::unique_ptr<Stmt> declaration();
};
