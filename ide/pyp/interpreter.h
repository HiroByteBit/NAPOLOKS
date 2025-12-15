#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "node.h"
#include "symboltable.h"

void st_init();
int get_var_int(char* name);
char* get_var_str(char* name);
void set_var_int(char* name, int val);
void set_var_str(char* name, char* val);

// Evaluate expressions
int eval(Node* n);

// Execute statements / AST
void exec(Node* n);

// Execute output arguments
void exec_out_args(Node* n);

// Optional: print AST for debugging
void print_ast(Node* n);

#endif
