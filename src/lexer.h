#pragma once
#include <vector>
#include <string>
#include "token.h"

class Lexer {
public:
    explicit Lexer(std::string source);
    std::vector<Token> scanTokens();
private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0, current = 0, line = 1;

    bool isAtEnd() const;
    char advance();
    bool match(char expected);
    char peek() const;
    char peekNext() const;
    void addToken(TokenType type);
    void addToken(TokenType type, std::variant<std::monostate,double,std::string> literal);
    void scanToken();
};
