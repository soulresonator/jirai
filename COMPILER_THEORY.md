# 🧠 Compiler Theory & Foundations

The Jirai Compiler is built upon several foundational concepts in compiler design and parsing theory. This document explains the theory behind the implementation.

## 1. Transpilation vs Compilation
Strictly speaking, Jirai is a **Transpiler** (Source-to-Source Compiler) because it targets another high-level language (C) instead of assembly or machine code (like x86 or ARM).
*   **Why C?** C serves as an excellent intermediate representation (IR) because GCC/Clang already perform incredibly complex optimizations (loop unrolling, register allocation, etc.). Targeting C gives Jirai "free" optimization and cross-platform compilation.

## 2. Lexical Analysis (Scanning)
A language starts as a flat string of characters. Lexical analysis groups characters into **lexemes** and assigns them a **Token**.
*   **Theory**: Lexers typically use Finite State Automata (DFA/NFA) based on Regular Expressions.
*   **Jirai limits**: Instead of a tool like Lex/Flex, Jirai uses a hand-written ad-hoc lexer (`advance_tok()`) with a character lookahead mechanism for simplicity.

## 3. Syntax Analysis (Parsing)
Parsing ensures the tokens form valid grammar structures according to Context-Free Grammars (CFGs).
*   **Recursive Descent Parsing**: Jirai utilizes a top-down parser. It is essentially a set of mutually recursive functions (`parse_expr`, `parse_add`, `parse_mul`) where each function implements one production rule of the grammar.
*   **Operator Precedence**: Handled naturally by the call stack. The lowest precedence operators (like `=`) are evaluated first in the call chain, meaning they end up highest in the AST tree, ensuring that operations like `*` (which are called deepest) evaluate first.

## 4. Abstract Syntax Trees (AST)
An AST is a tree representation of the abstract syntactic structure of source code.
*   Unlike a Parse Tree, an AST omits "syntactic noise" like commas, parentheses, or semicolons. It strictly represents the operations. Example: `2 + 3` becomes a node `+` with children `2` and `3`.

## 5. Semantic Analysis & Symbol Tables
Checking rules that go beyond grammar rules, like type checking or variable scoping.
*   **Symbol Table**: A data structure linking identifiers to their scopes and types. Jirai uses an array to simulate local scopes for variables.
*   **Local Type Inference**: By propagating types upwards from the AST leaves (e.g., `5` is `int`, `2.0` is `float`), the compiler determines the type of the parent node (e.g., `5 + 2.0` becomes `float`). This removes the need for explicit type declarations on assignments.
