#ifndef PARSER_H
#define PARSER_H

#include "types.h"

extern Symbol local_syms[512];
extern int local_sym_count;

extern Symbol global_funcs[128];
extern int global_func_count;

extern int current_func_ret_type;

void clear_locals();
void add_local(const char* name, int type, int is_array);
void add_func(const char* name, int ret_type);

Symbol* lookup_local(const char* name);
Symbol* lookup_func(const char* name);

Node* new_node(NodeKind kind);
const char* type_to_c(int t);

Node* parse_prog();

#endif // PARSER_H
