#include "symboltable.h"

#include <stdlib.h>
#include <string.h>

#define MAX_VARS 1024

Var symtab[MAX_VARS];
int symcount = 0;

void st_init(void) {
    symcount = 0;
}

Var* find_var(char* name) {
    for (int i = 0; i < symcount; i++) {
        if (strcmp(symtab[i].name, name) == 0)
            return &symtab[i];
    }
    return NULL;
}
