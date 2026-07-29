# Panang

Panang is a tree-walking interpreter for a small, dynamically-typed,
food-themed scripting language, implemented in C++17. It supports variables,
functions with closures, control flow, and a minimal standard library, and is
built commit-by-commit as a from-scratch recursive-descent lexer, parser, and
interpreter.

## Grammar

```
program        → declaration* EOF ;
declaration    → recipeDecl | bowlDecl | statement ;
recipeDecl     → "recipe" IDENTIFIER "(" parameters? ")" block ;
parameters     → IDENTIFIER ( "," IDENTIFIER )* ;
bowlDecl       → "bowl" IDENTIFIER ( "=" expression )? ";" ;

statement      → exprStmt | ifStmt | whileStmt | forStmt | serveStmt | block ;
exprStmt       → expression ";" ;
ifStmt         → "if" "(" expression ")" statement ( "else" statement )? ;
whileStmt      → "while" "(" expression ")" statement ;
forStmt        → "for" "(" (bowlDecl|exprStmt|";") expression? ";" expression? ")" statement ;
serveStmt      → "serve" expression? ";" ;
block          → "{" declaration* "}" ;

expression     → assignment ;
assignment     → IDENTIFIER "=" assignment | logic_or ;
logic_or       → logic_and ( "or" logic_and )* ;
logic_and      → equality ( "and" equality )* ;
equality       → comparison ( ("=="|"!=") comparison )* ;
comparison     → term ( (">"|">="|"<"|"<=") term )* ;
term           → factor ( ("+"|"-") factor )* ;
factor         → unary ( ("*"|"/") unary )* ;
unary          → ("!"|"-") unary | call ;
call           → primary ( "(" arguments? ")" )* ;
arguments      → expression ( "," expression )* ;
primary        → NUMBER | STRING | "true" | "false" | "bland"
               | IDENTIFIER | "(" expression ")" ;

```

## Build

```
cmake -B build && cmake --build build
```

## Usage

_(to be filled in once the CLI is implemented)_
