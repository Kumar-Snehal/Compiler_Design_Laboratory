# Compiler Design Laboratory

This repository contains practical implementations of core compiler design phases, transitioning from manual implementations in C++ to automated tool-based generation using Lex (Flex) and Yacc (Bison), and culminating in intermediate code optimization.

## Laboratory Assignments

* **Lab A1**: Implements Thompson's Construction algorithm in C++ to convert Regular Expressions into epsilon-NFAs.
* **Lab A2**: Custom Lexical Analyzer built from scratch in C++ to tokenize keywords, identifiers, numbers (including scientific notation), and operators.
* **Lab A3**: Introduction to automated lexical analysis using the `Lex`/`Flex` tool to generate tokens from source code.
* **Lab A4**: Implementation of a Top-Down Parser (Recursive Descent with backtracking) in C++ for a given context-free grammar.
* **Lab A5**: Construction of an LL(1) Parser in C++, automating the generation of First/Follow sets and the parsing table.
* **Lab A6**: Introduction to syntax analysis using `Yacc`/`Bison` to parse and validate basic arithmetic expressions.
* **Lab A7**: Complete LR(0) Parser generator in C++, computing closures, transitions, and constructing the Action and GoTo tables.
* **Lab A8**: Development of a robust arithmetic calculator using `Lex` and `Yacc` with operator precedence and error handling.
* **Lab A9**: Construction and 90-degree text visualization of Abstract Syntax Trees (AST) using `Yacc` for arithmetic expressions.
* **Lab A10**: Comprehensive syntax analyzer for a custom programming language subset, parsing loops, conditionals, and declarations.
* **Lab A11**: Intermediate Code Optimization (Three-Address Code), implementing Basic Block identification, Control Flow Graphs (CFG), Constant Folding/Propagation, and Common Subexpression Elimination.

## Compilation and Running Guide

For in detail guide to run, the pdf report in each Lab Folder contains the steps to run the programs for the corresponding Lab.

### Standard C++ Files (Labs A1, A2, A4, A5, A7, A11)
To compile and run the standalone C++ parser and optimizer implementations:
```
# Compile the C++ file
g++ 22CS02009_KumarSnehal.cpp -o run

# Execute the output
./run
```

For standalone Lex scripts used for lexical analysis:
```
# Generate the lexer C code
flex filename.l

# Compile the generated C code
gcc lex.yy.c -o lexer -lfl

# Run the lexer
./lexer
```

For advanced syntax analyzers and evaluators utilizing both Lex and Yacc:
```
# Generate the parser C code and header file
yacc -d filename.y

# Generate the lexer C code
flex filename.l

# Compile both together
gcc lex.yy.c y.tab.c -o parser -lm

# Run the parser (provide input file if required by the program)
./parser input.txt
```
