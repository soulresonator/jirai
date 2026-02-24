#ifndef LEXER_H
#define LEXER_H

#include "types.h"

extern char* src_buf;
extern int src_pos;
extern Token current_tok;

void advance_tok();
void match(TokenType t);

#endif // LEXER_H
