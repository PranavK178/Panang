#pragma once
#include <string>
#include <variant>

enum class TokenType {
    // single-char
    LPAREN, RPAREN, LBRACE, RBRACE, COMMA, SEMICOLON, DOT,
    PLUS, MINUS, STAR, SLASH,
    // one/two-char
    BANG, BANG_EQUAL, EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL, LESS, LESS_EQUAL,
    // literals
    IDENTIFIER, STRING, NUMBER,
    // keywords
    BOWL, RECIPE, IF, ELSE, WHILE, FOR, SERVE,
    TRUE, FALSE, BLAND, AND, OR,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string lexeme;
    std::variant<std::monostate, double, std::string> literal;
    int line;
};
