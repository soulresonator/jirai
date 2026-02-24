#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"

char* src_buf;
int src_pos = 0;
Token current_tok;

void advance_tok() {
    while (src_buf[src_pos] != '\0') {
        if (isspace(src_buf[src_pos])) {
            src_pos++;
            continue;
        }
        if (src_buf[src_pos] == '#') {
            while (src_buf[src_pos] != '\0' && src_buf[src_pos] != '\n') src_pos++;
            continue;
        }
        
        char c = src_buf[src_pos];
        if (isalpha(c) || c == '_') {
            int i = 0;
            while (isalnum(src_buf[src_pos]) || src_buf[src_pos] == '_') {
                current_tok.text[i++] = src_buf[src_pos++];
            }
            current_tok.text[i] = '\0';
            
            if (!strcmp(current_tok.text, "main")) current_tok.type = T_KW_MAIN;
            else if (!strcmp(current_tok.text, "int")) current_tok.type = T_KW_INT;
            else if (!strcmp(current_tok.text, "float")) current_tok.type = T_KW_FLOAT;
            else if (!strcmp(current_tok.text, "char")) current_tok.type = T_KW_CHAR;
            else if (!strcmp(current_tok.text, "string")) current_tok.type = T_KW_STRING;
            else if (!strcmp(current_tok.text, "if")) current_tok.type = T_KW_IF;
            else if (!strcmp(current_tok.text, "elif")) current_tok.type = T_KW_ELIF;
            else if (!strcmp(current_tok.text, "else")) current_tok.type = T_KW_ELSE;
            else if (!strcmp(current_tok.text, "while")) current_tok.type = T_KW_WHILE;
            else if (!strcmp(current_tok.text, "for")) current_tok.type = T_KW_FOR;
            else if (!strcmp(current_tok.text, "in")) current_tok.type = T_KW_IN;
            else if (!strcmp(current_tok.text, "func")) current_tok.type = T_KW_FUNC;
            else if (!strcmp(current_tok.text, "return")) current_tok.type = T_KW_RETURN;
            else if (!strcmp(current_tok.text, "array")) current_tok.type = T_KW_ARRAY;
            else if (!strcmp(current_tok.text, "print")) current_tok.type = T_KW_PRINT;
            else current_tok.type = T_ID;
            return;
        }
        
        if (isdigit(c)) {
            int i = 0;
            while (isdigit(src_buf[src_pos])) {
                current_tok.text[i++] = src_buf[src_pos++];
            }
            if (src_buf[src_pos] == '.') {
                current_tok.text[i++] = src_buf[src_pos++];
                while (isdigit(src_buf[src_pos])) {
                    current_tok.text[i++] = src_buf[src_pos++];
                }
                current_tok.text[i] = '\0';
                current_tok.type = T_FLOAT_LIT;
                return;
            }
            current_tok.text[i] = '\0';
            current_tok.type = T_INT_LIT;
            return;
        }
        
        if (c == '"') {
            src_pos++;
            int i = 0;
            while (src_buf[src_pos] != '\0' && src_buf[src_pos] != '"') {
                current_tok.text[i++] = src_buf[src_pos++];
            }
            if (src_buf[src_pos] == '"') src_pos++;
            current_tok.text[i] = '\0';
            current_tok.type = T_STR_LIT;
            return;
        }
        
        if (c == '\'') {
            src_pos++;
            current_tok.text[0] = src_buf[src_pos++];
            if (src_buf[src_pos] == '\'') src_pos++;
            current_tok.text[1] = '\0';
            current_tok.type = T_CHAR_LIT;
            return;
        }
        
        if (!strncmp(&src_buf[src_pos], "//", 2)) { current_tok.type = T_DSLASH; strcpy(current_tok.text, "//"); src_pos += 2; return; }
        if (!strncmp(&src_buf[src_pos], "==", 2)) { current_tok.type = T_EQEQ; strcpy(current_tok.text, "=="); src_pos += 2; return; }
        if (!strncmp(&src_buf[src_pos], "!=", 2)) { current_tok.type = T_NEQ; strcpy(current_tok.text, "!="); src_pos += 2; return; }
        if (!strncmp(&src_buf[src_pos], "<=", 2)) { current_tok.type = T_LTE; strcpy(current_tok.text, "<="); src_pos += 2; return; }
        if (!strncmp(&src_buf[src_pos], ">=", 2)) { current_tok.type = T_GTE; strcpy(current_tok.text, ">="); src_pos += 2; return; }
        
        char op[2] = {c, '\0'};
        strcpy(current_tok.text, op);
        src_pos++;
        switch (c) {
            case '+': current_tok.type = T_PLUS; return;
            case '-': current_tok.type = T_MINUS; return;
            case '*': current_tok.type = T_STAR; return;
            case '/': current_tok.type = T_SLASH; return;
            case '%': current_tok.type = T_PCT; return;
            case '^': current_tok.type = T_CARET; return;
            case '=': current_tok.type = T_EQ; return;
            case ':': current_tok.type = T_COLON; return;
            case ',': current_tok.type = T_COMMA; return;
            case '{': current_tok.type = T_LBRACE; return;
            case '}': current_tok.type = T_RBRACE; return;
            case '(': current_tok.type = T_LPAREN; return;
            case ')': current_tok.type = T_RPAREN; return;
            case '[': current_tok.type = T_LBRACKET; return;
            case ']': current_tok.type = T_RBRACKET; return;
            case '<': current_tok.type = T_LT; return;
            case '>': current_tok.type = T_GT; return;
        }
        
        printf("Lexer error: unknown character '%c'\n", c);
        exit(1);
    }
    current_tok.type = T_EOF;
    strcpy(current_tok.text, "EOF");
}

void match(TokenType t) {
    if (current_tok.type == t) {
        advance_tok();
    } else {
        printf("Syntax error: Expected token %d, got '%s'\n", t, current_tok.text);
        exit(1);
    }
}
