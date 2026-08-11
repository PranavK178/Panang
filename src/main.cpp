#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "errors.h"

int runFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        std::cerr << "Cannot open file: " << path << "\n";
        return 74;
    }
    std::stringstream buf;
    buf << f.rdbuf();

    bool hadError = false;
    bool hadRuntimeError = false;

    try {
        Lexer lexer(buf.str());
        auto tokens = lexer.scanTokens();
        Parser parser(tokens);
        auto stmts = parser.parse();
        Interpreter interp;
        try {
            for (auto& s : stmts) interp.execute(s.get());
        } catch (RuntimeError& e) {
            reportError(e.line, "", e.msg);
            hadRuntimeError = true;
        }
    } catch (ParseError& e) {
        reportError(e.line, "", e.msg);
        hadError = true;
    } catch (std::vector<ParseError>& errors) {
        for (auto& e : errors) reportError(e.line, "", e.msg);
        hadError = true;
    }

    if (hadError) return 65;
    if (hadRuntimeError) return 70;
    return 0;
}

void runRepl() {
    Interpreter interp; // one persistent Interpreter/environment across lines
    std::string line;
    std::cout << "> ";
    while (std::getline(std::cin, line)) {
        try {
            Lexer lexer(line);
            auto tokens = lexer.scanTokens();

            bool printedExpr = false;
            try {
                Parser exprParser(tokens);
                auto expr = exprParser.parseExpression();
                if (expr != nullptr && exprParser.atEnd()) {
                    Value result = interp.evaluate(expr.get());
                    std::cout << stringify(result) << "\n";
                    printedExpr = true;
                }
            } catch (ParseError&) {
                // Not a bare expression; fall through to normal statement parsing.
            }

            if (!printedExpr) {
                Parser parser(tokens);
                auto stmts = parser.parse();
                for (auto& s : stmts) interp.execute(s.get());
            }
        } catch (ParseError& e) {
            reportError(e.line, "", e.msg);
        } catch (std::vector<ParseError>& errors) {
            for (auto& e : errors) reportError(e.line, "", e.msg);
        } catch (RuntimeError& e) {
            reportError(e.line, "", e.msg);
        }
        std::cout << "> ";
    }
}

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: panang [script]\n";
        return 64;
    } else if (argc == 2) {
        return runFile(argv[1]);
    } else {
        runRepl();
        return 0;
    }
}
