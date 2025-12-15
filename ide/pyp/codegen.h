#ifndef CODEGEN_H
#define CODEGEN_H

#include "node.h"

void codegen_init(const char* filename);
void codegen(Node* n);
void codegen_finish(void);

// static void gen_stmt(Node* n);
// static void gen_expr(Node* n);
// static void gen_out(Node* n);
// static void gen_newline(void);

#endif