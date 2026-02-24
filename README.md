# 🚀 Jirai Compiler

A lightweight transpiler building a completely new programming language called **Jirai**, directly mapped and transpiled to optimized C.

## Overview
Jirai is a dynamically-feeling but statically-typed language with features like local type inference, robust loop structures, 1-based arrays, and automatic type promotions. It translates `.jir` source files into `.c` and automatically invokes the GNU C Compiler (`gcc`) to build raw native executables.

## Documentation
The project is thoroughly documented to serve as an educational resource for learning compiler architecture:

*   📖 [Jirai Language Guide](JIRAI_GUIDE.md) - Learn the syntax, semantics, and how to write code in Jirai.
*   🏗️ [Compiler Structure](COMPILER_STRUCTURE.md) - A step-by-step breakdown of the `jirai.c` source code, from Lexer to Code Gen.
*   🧠 [Compiler Theory](COMPILER_THEORY.md) - Understand the academic theories applied to build the pipeline (ASTs, Recursive Descent, Symbol Tables).

## Getting Started

### Prerequisites
**⚠️ IMPORTANT:** The Jirai compiler operates by transpiling to C code and automatically building the binary. You **MUST** have GCC and CMake installed on your system.
*   **Linux/macOS:** `gcc` and `cmake` are usually available, or installable via `apt install build-essential cmake` / `brew install cmake`.
*   **Windows:** Install MinGW/CMake or use WSL to get `gcc` and `cmake`.

### 1. Installation
First, clone the repository to your local machine:
```bash
git clone https://github.com/soulresonator/jirai
cd jirai
```
This repository provides automated installation scripts using CMake. You can build the compiler and add it to your system PATH with a single command:
```bash
./scripts/install.sh
```
*Note: This script will run `compile.sh` to generate the `build/` folder using CMake and `copy_to_path.sh` to install the `jirai` executable into `/usr/local/bin/` (may require `sudo` password).*

### 2. Compile a Jirai File
Write your Jirai code into a `.jir` file (see `test/test.jirai` or write your own!). Run the compiler on it:
```bash
jirai test/hello_world.jir
```
This command will:
1. Parse the `.jir` file
2. Generate a `.c` file
3. Invoke `gcc` to output an executable

### 3. Run the Output
```bash
./test/hello_world
```

## Features at a Glance
- Single-pass continuous parsing logic.
- Entirely hand-written Lexer & Parser (No Flex/Bison).
- Memory-tracked Recursive Abstract Syntax Tree (AST).
- Local Symbol scoping.
- Automatic Translation of higher-level idioms (e.g. `a ^ b` into `pow(a, b)`).

Enjoy experimenting with Jirai!
