#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"

namespace {
std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::DOT: return "DOT";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::BANG: return "BANG";
        case TokenType::BANG_EQUAL: return "BANG_EQUAL";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::GREATER: return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::STRING: return "STRING";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::BOWL: return "BOWL";
        case TokenType::RECIPE: return "RECIPE";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";
        case TokenType::FOR: return "FOR";
        case TokenType::SERVE: return "SERVE";
        case TokenType::TRUE: return "TRUE";
        case TokenType::FALSE: return "FALSE";
        case TokenType::BLAND: return "BLAND";
        case TokenType::AND: return "AND";
        case TokenType::OR: return "OR";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
    }
    return "UNKNOWN";
}
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: panang <script>\n";
        return 64;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 74;
    }
    std::stringstream buf;
    buf << file.rdbuf();

    Lexer lexer(buf.str());
    auto tokens = lexer.scanTokens();
    for (const auto& token : tokens) {
        std::cout << tokenTypeName(token.type) << " " << token.lexeme
                   << " (line " << token.line << ")\n";
    }
    return 0;
}
