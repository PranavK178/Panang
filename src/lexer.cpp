#include "lexer.h"
#include <stdexcept>
#include <cctype>
#include <unordered_map>

namespace {
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isAlpha(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool isAlphaNumeric(char c) { return isAlpha(c) || isDigit(c); }

const std::unordered_map<std::string, TokenType> keywords = {
    {"bowl", TokenType::BOWL}, {"recipe", TokenType::RECIPE},
    {"if", TokenType::IF}, {"else", TokenType::ELSE},
    {"while", TokenType::WHILE}, {"for", TokenType::FOR},
    {"serve", TokenType::SERVE}, {"true", TokenType::TRUE},
    {"false", TokenType::FALSE}, {"bland", TokenType::BLAND},
    {"and", TokenType::AND}, {"or", TokenType::OR}
};
}

Lexer::Lexer(std::string source) : source(std::move(source)) {}

bool Lexer::isAtEnd() const {
    return current >= (int)source.size();
}

char Lexer::advance() {
    return source[current++];
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;
    if (source[current] != expected) return false;
    current++;
    return true;
}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Lexer::peekNext() const {
    if (current + 1 >= (int)source.size()) return '\0';
    return source[current + 1];
}

void Lexer::addToken(TokenType type) {
    addToken(type, std::monostate{});
}

void Lexer::addToken(TokenType type, std::variant<std::monostate,double,std::string> literal) {
    std::string text = source.substr(start, current - start);
    tokens.push_back(Token{type, text, std::move(literal), line});
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LPAREN); break;
        case ')': addToken(TokenType::RPAREN); break;
        case '{': addToken(TokenType::LBRACE); break;
        case '}': addToken(TokenType::RBRACE); break;
        case ',': addToken(TokenType::COMMA); break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '.': addToken(TokenType::DOT); break;
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '!': addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG); break;
        case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
        case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
        case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH);
            }
            break;
        case ' ': case '\r': case '\t':
            break;
        case '\n':
            line++;
            break;
        case '"': {
            std::string result;
            while (peek() != '"' && !isAtEnd()) {
                char ch = advance();
                if (ch == '\n') line++;
                if (ch == '\\') {
                    char esc = advance();
                    switch (esc) {
                        case 'n': result += '\n'; break;
                        case 't': result += '\t'; break;
                        case '\\': result += '\\'; break;
                        case '"': result += '"'; break;
                        default:
                            throw std::runtime_error("[line " + std::to_string(line) + "] Error: Invalid escape sequence.");
                    }
                } else {
                    result += ch;
                }
            }
            if (isAtEnd())
                throw std::runtime_error("[line " + std::to_string(line) + "] Error: Unterminated string.");
            advance();
            addToken(TokenType::STRING, result);
            break;
        }
        default:
            if (isDigit(c)) {
                while (isDigit(peek())) advance();
                if (peek() == '.' && isDigit(peekNext())) {
                    advance();
                    while (isDigit(peek())) advance();
                }
                double value = std::stod(source.substr(start, current - start));
                addToken(TokenType::NUMBER, value);
                break;
            }
            if (isAlpha(c)) {
                while (isAlphaNumeric(peek())) advance();
                std::string text = source.substr(start, current - start);
                auto it = keywords.find(text);
                addToken(it != keywords.end() ? it->second : TokenType::IDENTIFIER);
                break;
            }
            throw std::runtime_error("[line " + std::to_string(line) + "] Error: Unexpected character.");
    }
}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }
    tokens.push_back(Token{TokenType::END_OF_FILE, "", std::monostate{}, line});
    return tokens;
}
