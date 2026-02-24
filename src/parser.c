#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"

Symbol local_syms[512];
int local_sym_count = 0;

Symbol global_funcs[128];
int global_func_count = 0;

void clear_locals() {
    local_sym_count = 0;
}

void add_local(const char* name, int type, int is_array) {
    strcpy(local_syms[local_sym_count].name, name);
    local_syms[local_sym_count].type = type;
    local_syms[local_sym_count].is_array = is_array;
    local_sym_count++;
}

void add_func(const char* name, int ret_type) {
    strcpy(global_funcs[global_func_count].name, name);
    global_funcs[global_func_count].type = ret_type;
    global_func_count++;
}

Symbol* lookup_local(const char* name) {
    for (int i = 0; i < local_sym_count; i++) {
        if (!strcmp(local_syms[i].name, name)) return &local_syms[i];
    }
    return NULL;
}

Symbol* lookup_func(const char* name) {
    for (int i = 0; i < global_func_count; i++) {
        if (!strcmp(global_funcs[i].name, name)) return &global_funcs[i];
    }
    return NULL;
}

Node* new_node(NodeKind kind) {
    Node* n = (Node*)calloc(1, sizeof(Node));
    n->kind = kind;
    return n;
}

const char* type_to_c(int t) {
    switch(t) {
        case TY_INT: return "int";
        case TY_FLOAT: return "float";
        case TY_CHAR: return "char";
        case TY_STRING: return "char*";
        case TY_VOID: return "void";
    }
    return "int"; // fallback
}

// Forward declarations
Node* parse_expr();
Node* parse_block();

int parse_type_id() {
    if (current_tok.type == T_KW_INT) { advance_tok(); return TY_INT; }
    if (current_tok.type == T_KW_FLOAT) { advance_tok(); return TY_FLOAT; }
    if (current_tok.type == T_KW_CHAR) { advance_tok(); return TY_CHAR; }
    if (current_tok.type == T_KW_STRING) { advance_tok(); return TY_STRING; }
    printf("Expected type (int, float, char, string), got '%s'\n", current_tok.text);
    exit(1);
}

Node* parse_primary() {
    if (current_tok.type == T_LPAREN) {
        match(T_LPAREN);
        Node* n = parse_expr();
        match(T_RPAREN);
        return n;
    }
    if (current_tok.type == T_INT_LIT) {
        Node* n = new_node(N_INT);
        n->intval = atoi(current_tok.text);
        advance_tok();
        return n;
    }
    if (current_tok.type == T_FLOAT_LIT) {
        Node* n = new_node(N_FLOAT);
        n->floatval = atof(current_tok.text);
        advance_tok();
        return n;
    }
    if (current_tok.type == T_CHAR_LIT) {
        Node* n = new_node(N_CHAR);
        n->intval = current_tok.text[0];
        advance_tok();
        return n;
    }
    if (current_tok.type == T_STR_LIT) {
        Node* n = new_node(N_STRING);
        strcpy(n->name, current_tok.text);
        advance_tok();
        return n;
    }
    if (current_tok.type == T_ID) {
        char id[64];
        strcpy(id, current_tok.text);
        advance_tok();
        if (current_tok.type == T_LPAREN) { // Function Call
            match(T_LPAREN);
            Node* n = new_node(N_CALL);
            strcpy(n->name, id);
            Node* a_head = NULL; Node* a_tail = NULL;
            while (current_tok.type != T_RPAREN && current_tok.type != T_EOF) {
                Node* a = parse_expr();
                if (!a_head) a_head = a_tail = a;
                else { a_tail->next = a; a_tail = a; }
                if (current_tok.type == T_COMMA) advance_tok();
            }
            match(T_RPAREN);
            n->left = a_head;
            return n;
        } else if (current_tok.type == T_LBRACKET) { // Array access
            match(T_LBRACKET);
            Node* n = new_node(N_ARR_ACC);
            strcpy(n->name, id);
            n->left = parse_expr();
            match(T_RBRACKET);
            return n;
        } else { // Variable
            Node* n = new_node(N_VAR);
            strcpy(n->name, id);
            return n;
        }
    }
    printf("Syntax error: unexpected token '%s' in expression\n", current_tok.text);
    exit(1);
}

Node* parse_pow() {
    Node* left = parse_primary();
    while (current_tok.type == T_CARET) {
        int op = current_tok.type;
        advance_tok();
        Node* right = parse_primary();
        Node* n = new_node(N_BINOP);
        n->intval = op; n->left = left; n->right = right; left = n;
    }
    return left;
}

Node* parse_mul() {
    Node* left = parse_pow();
    while (current_tok.type == T_STAR || current_tok.type == T_SLASH || 
           current_tok.type == T_DSLASH || current_tok.type == T_PCT) {
        int op = current_tok.type;
        advance_tok();
        Node* right = parse_pow();
        Node* n = new_node(N_BINOP);
        n->intval = op; n->left = left; n->right = right; left = n;
    }
    return left;
}

Node* parse_add() {
    Node* left = parse_mul();
    while (current_tok.type == T_PLUS || current_tok.type == T_MINUS) {
        int op = current_tok.type;
        advance_tok();
        Node* right = parse_mul();
        Node* n = new_node(N_BINOP);
        n->intval = op; n->left = left; n->right = right; left = n;
    }
    return left;
}

Node* parse_rel() {
    Node* left = parse_add();
    while (current_tok.type == T_EQEQ || current_tok.type == T_NEQ ||
           current_tok.type == T_LT || current_tok.type == T_LTE ||
           current_tok.type == T_GT || current_tok.type == T_GTE) {
        int op = current_tok.type;
        advance_tok();
        Node* right = parse_add();
        Node* n = new_node(N_BINOP);
        n->intval = op; n->left = left; n->right = right; left = n;
    }
    return left;
}

Node* parse_expr() {
    return parse_rel();
}

int infer_type(Node* n) {
    if (!n) return TY_UNKNOWN;
    if (n->kind == N_INT || n->kind == N_CHAR) return TY_INT;
    if (n->kind == N_FLOAT) return TY_FLOAT;
    if (n->kind == N_STRING) return TY_STRING;
    if (n->kind == N_VAR || n->kind == N_ARR_ACC) {
        Symbol* s = lookup_local(n->name);
        if (s) return s->type;
        return TY_INT;
    }
    if (n->kind == N_CALL) {
        Symbol* f = lookup_func(n->name);
        if (f) return f->type;
        return TY_INT;
    }
    if (n->kind == N_BINOP) {
        if (n->intval == T_SLASH || n->intval == T_CARET) return TY_FLOAT;
        if (n->intval == T_DSLASH || n->intval == T_PCT || n->intval == T_EQEQ ||
            n->intval == T_NEQ || n->intval == T_LT || n->intval == T_LTE ||
            n->intval == T_GT || n->intval == T_GTE) return TY_INT;
        
        int lt = infer_type(n->left);
        int rt = infer_type(n->right);
        if (lt == TY_FLOAT || rt == TY_FLOAT) return TY_FLOAT;
        return TY_INT;
    }
    return TY_INT;
}

int current_func_ret_type = TY_UNKNOWN;

Node* parse_stmt() {
    if (current_tok.type == T_KW_IF) {
        match(T_KW_IF); match(T_LPAREN);
        Node* n = new_node(N_IF);
        n->cond = parse_expr();
        match(T_RPAREN); match(T_LBRACE);
        n->body = parse_block();
        match(T_RBRACE);
        
        Node* curr = n;
        while (current_tok.type == T_KW_ELIF) {
            match(T_KW_ELIF); match(T_LPAREN);
            Node* el = new_node(N_IF);
            el->cond = parse_expr();
            match(T_RPAREN); match(T_LBRACE);
            el->body = parse_block();
            match(T_RBRACE);
            curr->els = el;
            curr = el;
        }
        if (current_tok.type == T_KW_ELSE) {
            match(T_KW_ELSE); match(T_LBRACE);
            Node* el = new_node(N_IF);
            el->body = parse_block();
            match(T_RBRACE);
            curr->els = el;
        }
        return n;
    }
    if (current_tok.type == T_KW_WHILE) {
        match(T_KW_WHILE); match(T_LPAREN);
        Node* n = new_node(N_WHILE);
        n->cond = parse_expr();
        match(T_RPAREN); match(T_LBRACE);
        n->body = parse_block();
        match(T_RBRACE);
        return n;
    }
    if (current_tok.type == T_KW_FOR) {
        match(T_KW_FOR); match(T_LPAREN);
        Node* n = new_node(N_FOR);
        strcpy(n->name, current_tok.text); match(T_ID);
        add_local(n->name, TY_INT, 0); // Loop var
        match(T_KW_IN);
        n->left = parse_expr();
        match(T_COLON);
        n->right = parse_expr();
        match(T_RPAREN); match(T_LBRACE);
        n->body = parse_block();
        match(T_RBRACE);
        return n;
    }
    if (current_tok.type == T_KW_PRINT) {
        match(T_KW_PRINT); match(T_LPAREN);
        Node* n = new_node(N_PRINT);
        n->left = parse_expr();
        n->typeval = infer_type(n->left);
        match(T_RPAREN);
        return n;
    }
    if (current_tok.type == T_KW_RETURN) {
        match(T_KW_RETURN);
        Node* n = new_node(N_RETURN);
        n->left = parse_expr();
        current_func_ret_type = infer_type(n->left);
        return n;
    }
    if (current_tok.type == T_ID) {
        char id[64];
        strcpy(id, current_tok.text);
        advance_tok();
        
        if (current_tok.type == T_COLON) {
            match(T_COLON);
            if (current_tok.type == T_KW_ARRAY) {
                match(T_KW_ARRAY); match(T_LT);
                int t = parse_type_id();
                match(T_GT);
                add_local(id, t, 1);
                Node* n = new_node(N_DECL);
                strcpy(n->name, id); n->typeval = t; n->intval = 1;
                return n;
            } else {
                int t = parse_type_id();
                add_local(id, t, 0);
                Node* n = new_node(N_DECL);
                strcpy(n->name, id); n->typeval = t; n->intval = 0;
                return n;
            }
        } else if (current_tok.type == T_EQ) {
            match(T_EQ);
            Node* n = new_node(N_ASSIGN);
            strcpy(n->name, id);
            n->left = parse_expr();
            
            Symbol* sym = lookup_local(id);
            if (!sym) { // Declare implicitly
                int t = infer_type(n->left);
                add_local(id, t, 0);
                n->typeval = t;
                n->intval = 1; 
            } else {
                n->typeval = sym->type;
                n->intval = 0;
            }
            return n;
        } else if (current_tok.type == T_LBRACKET) { // Array assignment
            match(T_LBRACKET);
            Node* idx = parse_expr();
            match(T_RBRACKET);
            match(T_EQ);
            Node* val = parse_expr();
            Node* n = new_node(N_ARR_ASSIGN);
            strcpy(n->name, id);
            n->left = idx;
            n->right = val;
            return n;
        } else if (current_tok.type == T_LPAREN) { // Procedure call
            match(T_LPAREN);
            Node* n = new_node(N_CALLSTMT);
            strcpy(n->name, id);
            Node* a_head = NULL; Node* a_tail = NULL;
            while (current_tok.type != T_RPAREN && current_tok.type != T_EOF) {
                Node* a = parse_expr();
                if (!a_head) a_head = a_tail = a;
                else { a_tail->next = a; a_tail = a; }
                if (current_tok.type == T_COMMA) advance_tok();
            }
            match(T_RPAREN);
            n->left = a_head;
            return n;
        }
    }
    printf("Syntax error: parsing statement at '%s'\n", current_tok.text);
    exit(1);
}

Node* parse_block() {
    Node* head = NULL; Node* tail = NULL;
    while (current_tok.type != T_RBRACE && current_tok.type != T_EOF) {
        Node* s = parse_stmt();
        if (!head) head = tail = s;
        else { tail->next = s; tail = s; }
    }
    return head;
}

Node* parse_prog() {
    Node* root = new_node(N_PROG);
    Node* tail = NULL;
    
    // Quick Pass over stream to pre-register function prototypes (Handles Out-of-order funcs)
    int saved_pos = src_pos; Token saved_tok = current_tok;
    while (current_tok.type != T_EOF) {
        if (current_tok.type == T_KW_FUNC) {
            advance_tok();
            if (current_tok.type == T_ID) add_func(current_tok.text, TY_FLOAT); 
        }
        advance_tok();
    }
    src_pos = saved_pos; current_tok = saved_tok;
    
    // Standard Pass
    while (current_tok.type != T_EOF) {
        if (current_tok.type == T_KW_MAIN) {
            match(T_KW_MAIN); match(T_LBRACE);
            clear_locals();
            Node* n = new_node(N_MAIN);
            n->body = parse_block();
            match(T_RBRACE);
            if (!root->left) root->left = tail = n;
            else { tail->next = n; tail = n; }
        } else if (current_tok.type == T_KW_FUNC) {
            match(T_KW_FUNC);
            char fname[64];
            strcpy(fname, current_tok.text);
            match(T_ID);
            
            clear_locals();
            current_func_ret_type = TY_UNKNOWN;
            
            match(T_LPAREN);
            Node* p_head = NULL; Node* p_tail = NULL;
            while (current_tok.type != T_RPAREN && current_tok.type != T_EOF) {
                char pname[64]; strcpy(pname, current_tok.text);
                match(T_ID); match(T_COLON);
                int pt = parse_type_id();
                add_local(pname, pt, 0);
                
                Node* p = new_node(N_DECL);
                strcpy(p->name, pname); p->typeval = pt;
                if (!p_head) p_head = p_tail = p;
                else { p_tail->next = p; p_tail = p; }
                
                if (current_tok.type == T_COMMA) advance_tok();
            }
            match(T_RPAREN); match(T_LBRACE);
            Node* fbody = parse_block();
            match(T_RBRACE);
            
            if (current_func_ret_type == TY_UNKNOWN) current_func_ret_type = TY_VOID;
            
            // Re-update symbol table with exact dynamically inferred type
            for (int i=0; i<global_func_count; i++) {
                if (!strcmp(global_funcs[i].name, fname)) global_funcs[i].type = current_func_ret_type;
            }
            
            Node* n = new_node(N_FUNC);
            strcpy(n->name, fname);
            n->typeval = current_func_ret_type;
            n->left = p_head; // parameters stored here
            n->body = fbody;
            if (!root->left) root->left = tail = n;
            else { tail->next = n; tail = n; }
        } else {
            printf("Syntax error: expected main or func, got '%s'\n", current_tok.text);
            exit(1);
        }
    }
    return root;
}
