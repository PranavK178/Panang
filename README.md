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

Run a script:

```
./build/panang examples/fibonacci.pn
```

Or start the interactive REPL by running with no arguments:

```
$ ./build/panang
> bowl x = 5;
> x + 1;
6
> plate("hi");
hi
```

## Language Tour

**`bowl`** declares a variable:

```
bowl name = "panang";
```

**`recipe`** declares a function:

```
recipe add(a, b) {
    serve a + b;
}
```

**`serve`** returns a value from a recipe:

```
recipe square(n) {
    serve n * n;
}
```

**`bland`** is the null/empty value:

```
bowl empty = bland;
```

**`plate(...)`** is the stdlib print function:

```
plate("hello, panang");
```

Control flow with `if`/`else`, `while`, and `for`:

```
if (x > 0) {
    plate("positive");
} else {
    plate("non-positive");
}

bowl i = 0;
while (i < 3) {
    plate(i);
    i = i + 1;
}

for (bowl j = 0; j < 3; j = j + 1) {
    plate(j);
}
```

## Design Notes

**Recursive descent over parser generators.** The parser is a hand-written
recursive-descent parser rather than a table-driven or generated parser
(e.g. yacc/bison-style). This keeps precedence explicit in code (one
function per grammar level: `equality`, `comparison`, `term`, `factor`,
`unary`, `call`, `primary`), makes error messages and panic-mode recovery
straightforward to control, and avoids a build-time code-generation step.

**Tree-walking over bytecode.** Panang interprets the AST directly rather
than compiling to a bytecode VM. This trades raw execution speed for a much
simpler implementation: no instruction set, no compiler pass, and the
Visitor-pattern dispatch maps directly onto the grammar's structure. For a
teaching/portfolio interpreter this simplicity is worth more than the
performance a bytecode VM would buy.

**Closures and the environment model.** Scoping uses a chain of
`Environment` objects linked via `std::shared_ptr`, one per block/call
frame, each holding a map of names to `Value`s and a pointer to its
enclosing environment. A `recipe` captures whichever `Environment` is
active *at the moment it is declared* (not at call time), which is what
gives nested recipes proper closures — each call to an outer recipe creates
a fresh call-frame environment, so a nested recipe declared inside it
captures that specific frame, letting patterns like a counter factory keep
independent, mutable state across calls.
