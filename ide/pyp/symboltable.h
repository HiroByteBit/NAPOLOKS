#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include "node.h"

typedef enum {
    TYPE_INT,
    TYPE_STR
} VarType;

typedef struct {
    char* name;
    VarType type;
    int initialized;
    int int_val;
    char* str_val;
} Var;

extern Var symtab[];
extern int symcount;

void st_init(void);
Var* find_var(char* name);

#endif
