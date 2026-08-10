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

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: panang <script>\n";
        return 64;
    }
    return runFile(argv[1]);
}
