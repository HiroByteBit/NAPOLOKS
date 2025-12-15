#include "semantics.h"

#include <stdlib.h>

#include "error.h"
#include "symboltable.h"

/* ============================================================
   Forward declarations
============================================================ */
static void sem_walk(Node* n);
static void sem_decl(Node* decl);

/* ============================================================
   Entry point
============================================================ */

void sem_check(Node* root) {
    sem_walk(root);
}

/* ============================================================
   Recursive AST walk
============================================================ */
static void sem_walk(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case ';':
            sem_walk(n->left);
            sem_walk(n->right);
            break;

        case 'D':
            sem_decl(n);
            break;

        default:
            sem_walk(n->left);
            sem_walk(n->mid);
            sem_walk(n->right);
            break;
    }
}

/* ============================================================
   Declaration handling
============================================================ */

static void sem_decl(Node* decl) {
    if (!decl || decl->nodetype != 'D')
        return;

    /* Determine declared type */
    VarType declared_type;

    if (decl->left->nodetype == 'i')
        declared_type = TYPE_INT;
    else if (decl->left->nodetype == 's')
        declared_type = TYPE_STR;
    else
        error("unknown type in declaration");

    /* Walk IdList */
    Node* idnode = decl->mid;

    while (idnode) {
        Node* current;

        if (idnode->nodetype == ',') {
            current = idnode->left;
            idnode = idnode->right;
        } else {
            current = idnode;
            idnode = NULL;
        }

        /* current can be:
           - 'I'  → simple declaration
           - 'A'  → declaration with initializer
        */

        if (current->nodetype == 'I') {
            if (find_var(current->name))
                error("redeclaration of variable");

            symtab[symcount++] = (Var){
                .name = current->name,
                .type = declared_type,
                .initialized = 0,
                .int_val = 0,
                .str_val = NULL};
        }

        else if (current->nodetype == 'A') {
            char* name = current->left->name;

            if (find_var(name))
                error("redeclaration of variable");

            Node* init = current->mid;

            if (declared_type == TYPE_INT) {
                if (init->nodetype == 'S')
                    error("cannot initialize int with string");
            } else { /* TYPE_STR */
                if (init->nodetype != 'S' && init->nodetype != 'I')
                    error("invalid initializer for string");
            }

            symtab[symcount++] = (Var){
                .name = name,
                .type = declared_type,
                .initialized = 0,
                .int_val = 0,
                .str_val = NULL};
        }

        else {
            error("invalid declaration node");
        }
    }
}

/*

typedef struct {
    char* name;
    SemType type;
    int initialized;  // 1 if initialized, 0 otherwise
} SemVar;

static SemVar semtab[MAX_VARS];
static int semcount = 0;

/* ============================================================
   Error
//
static void sem_error(const char* msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);
}

/* ============================================================
   Symbol lookup
//
static SemVar* sem_find(char* name) {
    for (int i = 0; i < semcount; i++)
        if (strcmp(semtab[i].name, name) == 0)
            return &semtab[i];
    return NULL;
}

/* ============================================================
   Expression typing
//
static SemType sem_expr(Node* n) {
    if (!n)
        return SEM_UNKNOWN;

    switch (n->nodetype) {
        case 'N':
            return SEM_INT;
        case 'S':
            return SEM_STR;
        case 'I': {
            SemVar* v = sem_find(n->name);
            if (!v)
                sem_error("Use of undeclared variable");
            if (!v->initialized)
                sem_error("Use of uninitialized variable");
            return v->type;
        }
        case '+':
        case '-':
        case '*':
        case '/': {
            if (sem_expr(n->left) != SEM_INT ||
                sem_expr(n->right) != SEM_INT)
                sem_error("Arithmetic operators require int operands");
            return SEM_INT;
        }
        case '~':
            if (sem_expr(n->left) != SEM_INT)
                sem_error("Unary minus requires int operand");
            return SEM_INT;
        default:
            sem_error("Invalid expression");
            return SEM_UNKNOWN;
    }
}

/* ============================================================
   Declaration
//
static void sem_decl(Node* n) {
    SemType declared = (n->left->nodetype == 'i') ? SEM_INT : SEM_STR;
    Node* cur = n->mid;

    while (cur) {
        Node* item;

        if (cur->nodetype == ',') {
            item = cur->left;
            cur = cur->right;
        } else {
            item = cur;
            cur = NULL;
        }

        char* name = NULL;
        SemType init_type = SEM_UNKNOWN;
        int initialized = 0;

        if (item->nodetype == 'I') {
            name = item->name;
        } else if (item->nodetype == 'A') {
            name = item->left->name;
            init_type = sem_expr(item->mid);
            initialized = 1;
        } else {
            sem_error("Invalid declaration");
        }

        if (sem_find(name))
            sem_error("Redeclaration of variable");

        if (init_type != SEM_UNKNOWN && init_type != declared)
            sem_error("Type mismatch in initialization");

        semtab[semcount++] = (SemVar){name, declared, initialized};
    }
}

/* ============================================================
   Assignment

static void sem_assign(Node* n) {
    SemVar* v = sem_find(n->left->name);
    if (!v)
        sem_error("Assignment to undeclared variable");

    SemType rhs = sem_expr(n->mid);
    if (rhs != v->type)
        sem_error("Type mismatch in assignment");

    v->initialized = 1;  // mark variable as initialized
}

/* ============================================================
   Output
//
static void sem_out(Node* n) {
    if (!n)
        return;

    if (n->nodetype == ',') {
        sem_out(n->left);
        sem_out(n->right);
        return;
    }

    sem_expr(n);  // this will check for initialization and type
}

/* ============================================================
   Driver
//
void sem_check(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case ';':
            sem_check(n->left);
            sem_check(n->right);
            break;
        case 'D':
            sem_decl(n);
            break;
        case 'A':
            sem_assign(n);
            break;
        case 'O':
            sem_out(n->left);
            break;
        default:
            sem_expr(n);
            break;
    }
}

*/