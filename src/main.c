#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"
#include "codegen.h"

// -----------------------------------------------------------------------------
// MAIN ENTRY POINT
// -----------------------------------------------------------------------------
int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Jirai Compiler V0.1.0\nUsage: %s [options] <source.jir>\n", argv[0]);
        return 1;
    }
    
    int mode_i = 0, mode_b = 0, mode_c = 0, mode_bc = 0;
    int primary_count = 0;
    char* out_bin_name = NULL;
    char* input_file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-V") == 0) {
            printf("Jirai Compiler V0.1.0\n");
            return 0;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-H") == 0) {
            printf("Jirai Compiler V0.1.0\n");
            printf("Usage: %s [options] <source.jir>\n\n", argv[0]);
            printf("Options:\n");
            printf("  -V, --version    Print version information and exit.\n");
            printf("  -H, --help       Print this help message and exit.\n");
            printf("  -i               Immediate temporary run (compile, run, delete binary).\n");
            printf("  -b               Build only (compile to binary, do not run).\n");
            printf("  -c               C only (compile to .c, do not compile to binary).\n");
            printf("  -bc              Build and keep C (compile to binary, keep .c, do not run).\n");
            printf("  -n <name>        Specify output binary name.\n");
            return 0;
        } else if (strcmp(argv[i], "-i") == 0) {
            mode_i = 1; primary_count++;
        } else if (strcmp(argv[i], "-b") == 0) {
            mode_b = 1; primary_count++;
        } else if (strcmp(argv[i], "-c") == 0) {
            mode_c = 1; primary_count++;
        } else if (strcmp(argv[i], "-bc") == 0) {
            mode_bc = 1; primary_count++;
        } else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 < argc) {
                out_bin_name = argv[++i];
            } else {
                printf("Error: -n requires an argument.\n");
                return 1;
            }
        } else {
            if (input_file == NULL) {
                input_file = argv[i];
            } else {
                printf("Error: Multiple input files not supported.\n");
                return 1;
            }
        }
    }

    if (primary_count > 1) {
        printf("Error: Multiple conflicting primary options provided.\n");
        return 1;
    }

    if (input_file == NULL) {
        printf("Error: No input file specified.\n");
        return 1;
    }

    int keep_c = 0;
    int do_compile_bin = 1;
    int do_run = 1;
    int keep_bin = 1;

    if (mode_i) { keep_c = 0; do_compile_bin = 1; do_run = 1; keep_bin = 0; }
    else if (mode_b) { keep_c = 0; do_compile_bin = 1; do_run = 0; keep_bin = 1; }
    else if (mode_c) { keep_c = 1; do_compile_bin = 0; do_run = 0; keep_bin = 0; }
    else if (mode_bc) { keep_c = 1; do_compile_bin = 1; do_run = 0; keep_bin = 1; }
    else { keep_c = 0; do_compile_bin = 1; do_run = 1; keep_bin = 1; }
    
    FILE* f = fopen(input_file, "rb");
    if (!f) {
        printf("Error: Could not open %s\n", input_file);
        return 1;
    }
    
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    src_buf = (char*)malloc(len + 1);
    fread(src_buf, 1, len, f);
    src_buf[len] = '\0';
    fclose(f);
    
    advance_tok();
    Node* ast = parse_prog();
    
    char out_name[256];
    char* dot = strrchr(input_file, '.');
    if (dot) {
        int dst = dot - input_file;
        strncpy(out_name, input_file, dst);
        out_name[dst] = '\0';
        strcat(out_name, ".c");
    } else {
        strcpy(out_name, input_file);
        strcat(out_name, ".c");
    }
    
    FILE* out = fopen(out_name, "w");
    if (!out) {
        printf("Error: Could not open %s for writing\n", out_name);
        return 1;
    }
    emit_c_prog(out, ast);
    fclose(out);
    
    char exec_name[256];
    if (out_bin_name) {
        strcpy(exec_name, out_bin_name);
    } else {
        strncpy(exec_name, out_name, strlen(out_name) - 2);
        exec_name[strlen(out_name) - 2] = '\0';
    }
    
    if (do_compile_bin) {
        char cmd[1024];
        snprintf(cmd, sizeof(cmd), "gcc %s -o %s -lm", out_name, exec_name);
        
        if (!do_run) printf("Compiling %s -> %s\n", input_file, exec_name);
        
        int ret = system(cmd);
        if (ret != 0) {
            printf("Error during GCC compilation.\n");
            if (!keep_c) remove(out_name);
            return 1;
        }
        if (!do_run) printf("Successfully built executable: ./%s\n", exec_name);
    } else {
        printf("Generated C file: %s\n", out_name);
    }
    
    if (!keep_c) {
        remove(out_name);
    }

    if (do_run) {
        char cmd[1024];
        if (exec_name[0] == '/' || (exec_name[0] == '.' && exec_name[1] == '/')) {
            snprintf(cmd, sizeof(cmd), "%s", exec_name);
        } else {
            snprintf(cmd, sizeof(cmd), "./%s", exec_name);
        }
        
        int ret = system(cmd);
        if (ret != 0) {
            printf("Program exited with non-zero status.\n");
        }
    }

    if (do_compile_bin && !keep_bin) {
        remove(exec_name);
    }
    
    return 0;
}
