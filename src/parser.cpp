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
    auto expr = primary();
    while (true) {
        if (match({TokenType::LPAREN})) {
            auto c = std::make_unique<CallExpr>();
            c->callee = std::move(expr);
            if (!check(TokenType::RPAREN)) {
                do { c->arguments.push_back(expression()); }
                while (match({TokenType::COMMA}));
            }
            c->paren = consume(TokenType::RPAREN, "Expect ')' after arguments.");
            c->line = c->paren.line;
            expr = std::move(c);
        } else break;
    }
    return expr;
}

std::unique_ptr<Expr> Parser::factor() {
    auto expr = unary();
    while (match({TokenType::STAR, TokenType::SLASH})) {
        Token op = previous();
        auto right = unary();
        auto b = std::make_unique<BinaryExpr>();
        b->left = std::move(expr); b->op = op; b->right = std::move(right);
        b->line = op.line;
        expr = std::move(b);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::term() {
    auto expr = factor();
    while (match({TokenType::PLUS, TokenType::MINUS})) {
        Token op = previous();
        auto right = factor();
        auto b = std::make_unique<BinaryExpr>();
        b->left = std::move(expr); b->op = op; b->right = std::move(right);
        b->line = op.line;
        expr = std::move(b);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::comparison() {
    auto expr = term();
    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL})) {
        Token op = previous();
        auto right = term();
        auto b = std::make_unique<BinaryExpr>();
        b->left = std::move(expr); b->op = op; b->right = std::move(right);
        b->line = op.line;
        expr = std::move(b);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::equality() {
    auto expr = comparison();
    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
        Token op = previous();
        auto right = comparison();
        auto b = std::make_unique<BinaryExpr>();
        b->left = std::move(expr); b->op = op; b->right = std::move(right);
        b->line = op.line;
        expr = std::move(b);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::logicAnd() {
    auto expr = equality();
    while (match({TokenType::AND})) {
        Token op = previous();
        auto right = equality();
        auto l = std::make_unique<LogicalExpr>();
        l->left = std::move(expr); l->op = op; l->right = std::move(right);
        l->line = op.line;
        expr = std::move(l);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::logicOr() {
    auto expr = logicAnd();
    while (match({TokenType::OR})) {
        Token op = previous();
        auto right = logicAnd();
        auto l = std::make_unique<LogicalExpr>();
        l->left = std::move(expr); l->op = op; l->right = std::move(right);
        l->line = op.line;
        expr = std::move(l);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::assignment() {
    auto expr = logicOr();
    if (match({TokenType::EQUAL})) {
        Token equals = previous();
        auto value = assignment();
        if (auto* v = dynamic_cast<VariableExpr*>(expr.get())) {
            auto a = std::make_unique<AssignExpr>();
            a->name = v->name; a->value = std::move(value); a->line = equals.line;
            return a;
        }
        throw ParseError{equals.line, "Invalid assignment target."};
    }
    return expr;
}

std::unique_ptr<Expr> Parser::expression() {
    return assignment();
}

std::unique_ptr<Expr> Parser::parseExpression() {
    return expression();
}

std::unique_ptr<Stmt> Parser::exprStatement() {
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    auto s = std::make_unique<ExpressionStmt>();
    s->expression = std::move(expr); s->line = previous().line;
    return s;
}

std::unique_ptr<Stmt> Parser::bowlDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");
    std::unique_ptr<Expr> initializer = nullptr;
    if (match({TokenType::EQUAL})) initializer = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    auto s = std::make_unique<BowlStmt>();
    s->name = name; s->initializer = std::move(initializer); s->line = name.line;
    return s;
}

std::unique_ptr<Stmt> Parser::block() {
    auto b = std::make_unique<BlockStmt>();
    while (!check(TokenType::RBRACE) && !isAtEnd())
        b->statements.push_back(declaration());
    consume(TokenType::RBRACE, "Expect '}' after block.");
    return b;
}

std::unique_ptr<Stmt> Parser::ifStatement() {
    consume(TokenType::LPAREN, "Expect '(' after 'if'.");
    auto cond = expression();
    consume(TokenType::RPAREN, "Expect ')' after if condition.");
    auto thenBranch = statement();
    std::unique_ptr<Stmt> elseBranch = nullptr;
    if (match({TokenType::ELSE})) elseBranch = statement();
    auto s = std::make_unique<IfStmt>();
    s->condition = std::move(cond); s->thenBranch = std::move(thenBranch);
    s->elseBranch = std::move(elseBranch);
    return s;
}

std::unique_ptr<Stmt> Parser::whileStatement() {
    consume(TokenType::LPAREN, "Expect '(' after 'while'.");
    auto cond = expression();
    consume(TokenType::RPAREN, "Expect ')' after condition.");
    auto body = statement();
    auto s = std::make_unique<WhileStmt>();
    s->condition = std::move(cond); s->body = std::move(body);
    return s;
}

std::unique_ptr<Stmt> Parser::forStatement() {
    consume(TokenType::LPAREN, "Expect '(' after 'for'.");

    std::unique_ptr<Stmt> initializer;
    if (match({TokenType::SEMICOLON})) {
        initializer = nullptr;
    } else if (match({TokenType::BOWL})) {
        initializer = bowlDeclaration();
    } else {
        initializer = exprStatement();
    }

    std::unique_ptr<Expr> condition = nullptr;
    if (!check(TokenType::SEMICOLON)) condition = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition.");

    std::unique_ptr<Expr> increment = nullptr;
    if (!check(TokenType::RPAREN)) increment = expression();
    consume(TokenType::RPAREN, "Expect ')' after for clauses.");

    auto body = statement();

    if (increment != nullptr) {
        auto incStmt = std::make_unique<ExpressionStmt>();
        incStmt->expression = std::move(increment);
        auto wrapped = std::make_unique<BlockStmt>();
        wrapped->statements.push_back(std::move(body));
        wrapped->statements.push_back(std::move(incStmt));
        body = std::move(wrapped);
    }

    if (condition == nullptr) {
        auto lit = std::make_unique<LiteralExpr>();
        lit->value = Value(true);
        condition = std::move(lit);
    }
    auto whileStmt = std::make_unique<WhileStmt>();
    whileStmt->condition = std::move(condition);
    whileStmt->body = std::move(body);
    body = std::move(whileStmt);

    if (initializer != nullptr) {
        auto wrapped = std::make_unique<BlockStmt>();
        wrapped->statements.push_back(std::move(initializer));
        wrapped->statements.push_back(std::move(body));
        body = std::move(wrapped);
    }

    return body;
}

std::unique_ptr<Stmt> Parser::serveStatement() {
    Token keyword = previous();
    std::unique_ptr<Expr> value = nullptr;
    if (!check(TokenType::SEMICOLON)) value = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after serve value.");
    auto s = std::make_unique<ServeStmt>();
    s->keyword = keyword; s->value = std::move(value);
    return s;
}

std::unique_ptr<Stmt> Parser::statement() {
    if (match({TokenType::LBRACE})) return block();
    if (match({TokenType::IF})) return ifStatement();
    if (match({TokenType::WHILE})) return whileStatement();
    if (match({TokenType::FOR})) return forStatement();
    if (match({TokenType::SERVE})) return serveStatement();
    return exprStatement();
}

std::unique_ptr<Stmt> Parser::recipeDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect recipe name.");
    consume(TokenType::LPAREN, "Expect '(' after recipe name.");
    std::vector<Token> params;
    if (!check(TokenType::RPAREN)) {
        do { params.push_back(consume(TokenType::IDENTIFIER, "Expect parameter name.")); }
        while (match({TokenType::COMMA}));
    }
    consume(TokenType::RPAREN, "Expect ')' after parameters.");
    consume(TokenType::LBRACE, "Expect '{' before recipe body.");
    auto bodyBlock = block();
    auto s = std::make_unique<RecipeStmt>();
    s->name = name; s->params = std::move(params);
    s->body = std::move(static_cast<BlockStmt*>(bodyBlock.get())->statements);
    return s;
}

std::unique_ptr<Stmt> Parser::declaration() {
    if (match({TokenType::BOWL})) return bowlDeclaration();
    if (match({TokenType::RECIPE})) return recipeDeclaration();
    return statement();
}

void Parser::synchronize() {
    advance();
    while (!isAtEnd()) {
        if (previous().type == TokenType::SEMICOLON) return;
        switch (peek().type) {
            case TokenType::RECIPE: case TokenType::BOWL: case TokenType::IF:
            case TokenType::WHILE: case TokenType::FOR: case TokenType::SERVE:
                return;
            default: break;
        }
        advance();
    }
}

std::vector<std::unique_ptr<Stmt>> Parser::parse() {
    std::vector<std::unique_ptr<Stmt>> stmts;
    std::vector<ParseError> errors;
    while (!isAtEnd()) {
        try { stmts.push_back(declaration()); }
        catch (ParseError& e) { errors.push_back(e); synchronize(); }
    }
    if (!errors.empty()) throw errors;
    return stmts;
}
