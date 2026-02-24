#include <stdio.h>
#include <string.h>
#include "codegen.h"
#include "parser.h"

void emit_expr(FILE* out, Node* n) {
    if (!n) return;
    if (n->kind == N_INT) { fprintf(out, "%d", n->intval); return; }
    if (n->kind == N_FLOAT) { fprintf(out, "%f", n->floatval); return; }
    if (n->kind == N_CHAR) { fprintf(out, "'%c'", (char)n->intval); return; }
    if (n->kind == N_STRING) { fprintf(out, "\"%s\"", n->name); return; }
    if (n->kind == N_VAR) { fprintf(out, "%s", n->name); return; }
    if (n->kind == N_ARR_ACC) { 
        // Automatically translated 1-based to 0-based syntax
        fprintf(out, "%s[(", n->name); emit_expr(out, n->left); fprintf(out, ") - 1]"); 
        return; 
    }
    if (n->kind == N_CALL) {
        fprintf(out, "%s(", n->name);
        for(Node* a = n->left; a; a = a->next) {
            emit_expr(out, a);
            if(a->next) fprintf(out, ", ");
        }
        fprintf(out, ")");
        return;
    }
    if (n->kind == N_BINOP) {
        if (n->intval == T_CARET) {
            fprintf(out, "pow((double)("); emit_expr(out, n->left); fprintf(out, "), (double)("); emit_expr(out, n->right); fprintf(out, "))");
        } else if (n->intval == T_SLASH) {
            fprintf(out, "((float)("); emit_expr(out, n->left); fprintf(out, ") / (float)("); emit_expr(out, n->right); fprintf(out, "))");
        } else if (n->intval == T_DSLASH) {
            fprintf(out, "((int)("); emit_expr(out, n->left); fprintf(out, ") / (int)("); emit_expr(out, n->right); fprintf(out, "))");
        } else {
            fprintf(out, "("); emit_expr(out, n->left);
            char* op = "";
            switch(n->intval) {
                case T_PLUS: op = "+"; break;
                case T_MINUS: op = "-"; break;
                case T_STAR: op = "*"; break;
                case T_PCT: op = "%"; break;
                case T_EQEQ: op = "=="; break;
                case T_NEQ: op = "!="; break;
                case T_LT: op = "<"; break;
                case T_LTE: op = "<="; break;
                case T_GT: op = ">"; break;
                case T_GTE: op = ">="; break;
            }
            fprintf(out, " %s ", op);
            emit_expr(out, n->right); fprintf(out, ")");
        }
    }
}

void emit_block(FILE* out, Node* body, int indent) {
    char space[32];
    memset(space, ' ', indent);
    space[indent] = '\0';
    
    while (body) {
        if (body->kind == N_DECL) {
            if (body->intval) { // Array buffer definition 
                fprintf(out, "%s%s* %s = calloc(4096, sizeof(%s));\n", space, type_to_c(body->typeval), body->name, type_to_c(body->typeval));
            } else {
                if (body->typeval == TY_STRING) fprintf(out, "%schar* %s = NULL;\n", space, body->name);
                else fprintf(out, "%s%s %s = 0;\n", space, type_to_c(body->typeval), body->name);
            }
        } else if (body->kind == N_ASSIGN) {
            if (body->intval) { // Combined inferenced declaration & assignment
                fprintf(out, "%s%s %s = ", space, type_to_c(body->typeval), body->name);
            } else {
                fprintf(out, "%s%s = ", space, body->name);
            }
            emit_expr(out, body->left);
            fprintf(out, ";\n");
        } else if (body->kind == N_ARR_ASSIGN) {
            fprintf(out, "%s%s[(", space, body->name);
            emit_expr(out, body->left);
            fprintf(out, ") - 1] = ");
            emit_expr(out, body->right);
            fprintf(out, ";\n");
        } else if (body->kind == N_CALLSTMT) {
            fprintf(out, "%s%s(", space, body->name);
            for(Node* a = body->left; a; a = a->next) {
                emit_expr(out, a);
                if(a->next) fprintf(out, ", ");
            }
            fprintf(out, ");\n");
        } else if (body->kind == N_PRINT) {
            fprintf(out, "%sprintf(", space);
            if (body->typeval == TY_INT) fprintf(out, "\"%%d\\n\", ");
            else if (body->typeval == TY_FLOAT) fprintf(out, "\"%%f\\n\", ");
            else if (body->typeval == TY_STRING) fprintf(out, "\"%%s\\n\", ");
            else if (body->typeval == TY_CHAR) fprintf(out, "\"%%c\\n\", ");
            else fprintf(out, "\"%%d\\n\", ");
            emit_expr(out, body->left);
            fprintf(out, ");\n");
        } else if (body->kind == N_RETURN) {
            fprintf(out, "%sreturn ", space);
            emit_expr(out, body->left);
            fprintf(out, ";\n");
        } else if (body->kind == N_IF) {
            fprintf(out, "%sif (", space);
            emit_expr(out, body->cond);
            fprintf(out, ") {\n");
            emit_block(out, body->body, indent + 4);
            fprintf(out, "%s}", space);
            
            Node* els = body->els;
            while(els) {
                if(els->cond) {
                    fprintf(out, " else if (");
                    emit_expr(out, els->cond);
                    fprintf(out, ") {\n");
                    emit_block(out, els->body, indent + 4);
                    fprintf(out, "%s}", space);
                } else {
                    fprintf(out, " else {\n");
                    emit_block(out, els->body, indent + 4);
                    fprintf(out, "%s}", space);
                }
                els = els->els;
            }
            fprintf(out, "\n");
        } else if (body->kind == N_WHILE) {
            fprintf(out, "%swhile (", space);
            emit_expr(out, body->cond);
            fprintf(out, ") {\n");
            emit_block(out, body->body, indent + 4);
            fprintf(out, "%s}\n", space);
        } else if (body->kind == N_FOR) {
            fprintf(out, "%sfor (int %s = ", space, body->name);
            emit_expr(out, body->left);
            fprintf(out, "; %s <= ", body->name);
            emit_expr(out, body->right);
            fprintf(out, "; %s++) {\n", body->name);
            emit_block(out, body->body, indent + 4);
            fprintf(out, "%s}\n", space);
        }
        body = body->next;
    }
}

void emit_c_prog(FILE* out, Node* root) {
    fprintf(out, "#include <stdio.h>\n");
    fprintf(out, "#include <stdlib.h>\n");
    fprintf(out, "#include <math.h>\n");
    fprintf(out, "#include <string.h>\n\n");
    
    // forward pass for declarations to allow decoupled procedure scopes
    Node* n = root->left;
    while (n) {
        if (n->kind == N_FUNC) {
            fprintf(out, "%s %s(", type_to_c(n->typeval), n->name);
            for(Node* p = n->left; p; p = p->next) {
                fprintf(out, "%s %s", type_to_c(p->typeval), p->name);
                if(p->next) fprintf(out, ", ");
            }
            fprintf(out, ");\n");
        }
        n = n->next;
    }
    fprintf(out, "\n");
    
    n = root->left;
    while (n) {
        if (n->kind == N_FUNC) {
            fprintf(out, "%s %s(", type_to_c(n->typeval), n->name);
            for(Node* p = n->left; p; p = p->next) {
                fprintf(out, "%s %s", type_to_c(p->typeval), p->name);
                if(p->next) fprintf(out, ", ");
            }
            fprintf(out, ") {\n");
            emit_block(out, n->body, 4);
            fprintf(out, "}\n\n");
        } else if (n->kind == N_MAIN) {
            fprintf(out, "int main() {\n");
            emit_block(out, n->body, 4);
            fprintf(out, "    return 0;\n}\n\n");
        }
        n = n->next;
    }
}
