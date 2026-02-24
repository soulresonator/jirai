#ifndef TYPES_H
#define TYPES_H

// -----------------------------------------------------------------------------
// TOKENIZER (LEXER) TYPES
// -----------------------------------------------------------------------------
typedef enum {
    T_EOF, T_ID, T_INT_LIT, T_FLOAT_LIT, T_CHAR_LIT, T_STR_LIT,
    T_KW_MAIN, T_KW_INT, T_KW_FLOAT, T_KW_CHAR, T_KW_STRING,
    T_KW_IF, T_KW_ELIF, T_KW_ELSE, T_KW_WHILE, T_KW_FOR, T_KW_IN,
    T_KW_FUNC, T_KW_RETURN, T_KW_ARRAY, T_KW_PRINT,
    T_PLUS, T_MINUS, T_STAR, T_SLASH, T_DSLASH, T_PCT, T_CARET,
    T_EQ, T_EQEQ, T_NEQ, T_LT, T_LTE, T_GT, T_GTE,
    T_COLON, T_COMMA, T_LBRACE, T_RBRACE, T_LPAREN, T_RPAREN, T_LBRACKET, T_RBRACKET
} TokenType;

typedef struct {
    TokenType type;
    char text[128];
} Token;

// -----------------------------------------------------------------------------
// AST & SYMBOL TABLE TYPES
// -----------------------------------------------------------------------------
enum Ty { TY_UNKNOWN, TY_INT, TY_FLOAT, TY_CHAR, TY_STRING, TY_VOID };

typedef struct {
    char name[64];
    int type; // Ty enum
    int is_array;
} Symbol;

typedef enum {
    N_INT, N_FLOAT, N_CHAR, N_STRING, N_VAR, N_ARR_ACC, N_CALL,
    N_BINOP, N_DECL, N_ASSIGN, N_ARR_ASSIGN, N_CALLSTMT,
    N_IF, N_WHILE, N_FOR, N_PRINT, N_RETURN, N_FUNC, N_MAIN, N_PROG
} NodeKind;

typedef struct Node {
    NodeKind kind;
    char name[64];
    int intval;
    float floatval;
    int typeval; // holds Ty
    
    struct Node* left;
    struct Node* right;
    struct Node* cond;
    struct Node* body;
    struct Node* els; // for if/elif/else chain
    struct Node* next; // general linked list
} Node;

#endif // TYPES_H
