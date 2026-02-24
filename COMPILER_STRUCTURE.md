# 🏗️ Compiler Structure: Step-by-Step

This guide explains the architecture of the Jirai compiler. It is broken down into smaller, manageable files representing the specific compiler stages, orchestrated by `CMake`.

## The New Multi-File Architecture
The source code is structured into headers under `include/` and implementations under `src/`:

*   **`include/types.h`**: Contains all the shared data structures such as Token types and AST Nodes.
*   **`include/lexer.h` & `src/lexer.c`**: Handles scanning characters into `Token` abstractions.
*   **`include/parser.h` & `src/parser.c`**: Constructs the Recursive Descent tree (AST) and type checks expressions.
*   **`include/codegen.h` & `src/codegen.c`**: Transpiles the AST strictly into standardized C code.
*   **`main.c`**: The orchestrator. Coordinates the `.jir` input, lexes, parses, codegens, and invokes GCC.

## Step 1: Lexical Analysis (The Lexer)
The lexer (or tokenizer) reads the raw `.jir` source code character-by-character and groups them into logical **Tokens**.
*   **Data Structures**: `TokenType` enum and `Token` struct.
*   **Key Function**: `advance_tok()` reads the text buffer (`src_buf`) and skips whitespace/comments. If it sees letters, it identifies keywords or identifiers. If numbers, literals.
*   **Usage**: The parser calls `match(expected_token)` to consume tokens.

## Step 2: AST Nodes & Symbol Table
Before parsing, we define what the parsed code looks like in memory.
*   **AST Node Setup**: `enum NodeKind` defines the different statement/expression types (e.g., `N_IF`, `N_BINOP`). `struct Node` is a recursive tree data type.
*   **Symbol Table**: We keep track of variables inside a scope. `local_syms` array stores `(name, type, is_array)`. `global_funcs` stores function signatures. 

## Step 3: Parsing Expressions (Recursive Descent)
Expressions are parsed respecting operator precedence, moving from lowest to highest precedence:
1.  `parse_expr()` -> Calls `parse_rel()` (Comparisons `==`, `<`, etc.)
2.  `parse_rel()` -> Calls `parse_add()` (`+`, `-`)
3.  `parse_add()` -> Calls `parse_mul()` (`*`, `/`, `//`, `%`)
4.  `parse_mul()` -> Calls `parse_pow()` (`^`)
5.  `parse_pow()` -> Calls `parse_primary()` (Literals, variables, grouped `(...)`)

## Step 4: Parsing Statements & Blocks
Statements are higher-level constructs formed from expressions.
*   `parse_stmt()`: Checks the current token (e.g., `if`, `while`, `for`, `func`) and constructs the matching AST node, often recursively calling `parse_block()`.
*   **Type Inference**: Handled dynamically during AST generation via `infer_type(Node* n)`.

## Step 5: Code Generation
The AST is walked recursively to emit raw C code.
*   `emit_expr()`: Converts expression nodes into C string equivalents (e.g., converting `^` to `pow()`).
*   `emit_block()`: Handles indentation, auto-translates 1-based Jira logic to 0-based C logic (e.g., `arr[(i) - 1]`).
*   `emit_c_prog()`: Orchestrates the entire C file generation including `#includes` and forward declarations.

## Step 6: Compilation Pipeline
The main entry point:
1. Opens the `.jir` file.
2. Calls `parse_prog()` to build the AST.
3. Opens a `.c` file and calls `emit_c_prog()`.
4. Uses `system()` to invoke `gcc` automatically linking `<math.h>` (`-lm`), producing an executable!
