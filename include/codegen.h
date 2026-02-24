#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>
#include "types.h"

void emit_c_prog(FILE* out, Node* root);

#endif // CODEGEN_H
