# 📖 Jirai Language Guide

Welcome to **Jirai**! This is a simple, statically typed language featuring local type inference, clean syntax, and seamless compilation to native executables via C transpilation.

## 1. Comments
Comments in Jirai start with `#` and run to the end of the line.
```jirai
# This is a comment
```

## 2. Variables and Types
Jirai supports `int`, `float`, `char`, and `string`.

**Explicit typing:**
```jirai
x: int
y: float
c: char
name: string
```

**Type Inference:**
When initialized immediately, the type is inferred.
```jirai
x = 10       # Inferred as int
y = 2.5      # Inferred as float
c = 'a'      # Inferred as char
name = "hi"  # Inferred as string
```
*Note: Once declared, a variable's type cannot change.*

## 3. Arithmetic Operations
Jirai supports standard operations with automatic type promotion (e.g., `int + float -> float`).
*   `+`, `-`, `*`
*   `/` (Always returns float)
*   `//` (Integer division)
*   `%` (Modulo)
*   `^` (Power, mapped to `pow()`)

## 4. Control Flow

### If / Elif / Else
```jirai
if (x > 10) {
    print("Greater")
} elif (x == 10) {
    print("Equal")
} else {
    print("Lesser")
}
```

### While Loop
```jirai
while (x > 0) {
    x = x - 1
}
```

### For Range Loop
Iterates through an inclusive range.
```jirai
for (i in 1:10) {
    print(i)
}
```

## 5. Functions
Functions require explicit parameter types. The return type is inferred from the `return` statement.
```jirai
func add(a: int, b: int) {
    return a + b
}
```

## 6. Arrays
Arrays in Jirai are **1-based** (indexing starts at 1, translated safely to 0-based in C).
```jirai
arr: array<int>
arr[1] = 100
arr[2] = 200
print(arr[1])
```

## 7. Printing output
Use the built-in `print()` function.
```jirai
print("Hello, Jirai!")
```

## 8. Compiling and Running

Compile and run your Jirai programs using the `jirai` command.

**Default Mode:**
Compiles the code, builds the native binary, executes it immediately, and keeps the binary.
```bash
jirai program.jir
```

**Immediate Temporary Run (`-i`):**
Compiles, runs, and cleans up completely. No binary or C file is left behind on the disk.
```bash
jirai -i program.jir
```

**Build Only (`-b`):**
Compiles to a native binary executable but does not run it.
```bash
jirai -b program.jir
```

**Additional Options:**
- `-c`: Transpile to C code only, do not build a binary.
- `-bc`: Build the binary and keep the generated C code.
- `-n <name>`: Specify a custom output binary name (e.g., `jirai -b -n myapp program.jir`).
- `-V` / `--version`: Show compiler version.
- `-H` / `--help`: Show all available CLI options.
