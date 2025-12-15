#include "interpreter.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "error.h"
#include "node.h"
#include "symboltable.h"

/* ------------------------------------------------------------
   Getters
------------------------------------------------------------ */

int get_var_int(char* name) {
    Var* v = find_var(name);
    if (!v || v->type != TYPE_INT)
        error("variable is not an int");
    if (!v->initialized)
        error("use of uninitialized int variable");
    return v->int_val;
}

char* get_var_str(char* name) {
    Var* v = find_var(name);
    if (!v || v->type != TYPE_STR)
        error("variable is not a string");
    if (!v->initialized)
        error("use of uninitialized string variable");
    return v->str_val;
}

/* ------------------------------------------------------------
   Setters (ASSIGNMENT / INITIALIZATION)
------------------------------------------------------------ */

void set_var_int(char* name, int val) {
    Var* v = find_var(name);

    if (!v)
        error("assignment to undeclared variable");

    if (v->type != TYPE_INT)
        error("cannot assign int to non-int variable");

    v->int_val = val;
    v->initialized = 1;
}

void set_var_str(char* name, char* val) {
    Var* v = find_var(name);

    if (!v)
        error("assignment to undeclared variable");

    if (v->type != TYPE_STR)
        error("cannot assign string to non-string variable");

    free(v->str_val);
    v->str_val = strdup(val);
    v->initialized = 1;
}

/* ============================================================
   EXPRESSION EVALUATION (INT ONLY)
============================================================ */

int eval(Node* n) {
    if (!n)
        return 0;

    switch (n->nodetype) {
        case 'N':
            return n->value;

        case 'I':
            return get_var_int(n->name);

        case '+':
            return eval(n->left) + eval(n->right);

        case '-':
            return eval(n->left) - eval(n->right);

        case '*':
            return eval(n->left) * eval(n->right);

        case '/':
            return eval(n->left) / eval(n->right);

        case '~':
            return -eval(n->left);

        default:
            error("invalid numeric expression");
            return 0;
    }
}

/* ============================================================
   OUT STATEMENT
============================================================ */

void exec_out_args(Node* n) {
    if (!n)
        return;

    if (n->nodetype == ',') {
        exec_out_args(n->left);
        exec_out_args(n->right);
        return;
    }

    switch (n->nodetype) {
        case 'N':
            printf("%d", n->value);
            break;

        case 'S':
            printf("%s", n->name);
            break;

        case 'I': {
            Var* v = find_var(n->name);
            if (!v)
                error("use of undeclared variable");

            if (!v->initialized)
                error("use of uninitialized variable");

            if (v->type == TYPE_INT)
                printf("%d", v->int_val);
            else
                printf("%s", v->str_val);
            break;
        }

        default:
            printf("%d", eval(n));
    }
}

/* ============================================================
   DECLARATION HELPERS
============================================================ */

void exec_decl_single(Node* n, VarType declared_type) {
    if (!n)
        return;

    if (n->nodetype == 'I') {
        Var* v = find_var(n->name);

        if (v && v->initialized)
            error("redeclaration of variable");

        if (!v) {
            error("internal error: symbol missing during execution");
        }

        /* Default initialization */
        if (declared_type == TYPE_INT)
            v->int_val = 0;
        else
            v->str_val = strdup("");

        v->initialized = 1;
    }

    else if (n->nodetype == 'A') {
        char* name = n->left->name;
        Var* v = find_var(name);

        if (v && v->initialized)
            error("redeclaration of variable");

        if (!v)
            error("internal error: symbol missing during execution");

        if (declared_type == TYPE_INT) {
            if (n->mid->nodetype == 'S')
                error("cannot assign string to int variable");

            v->int_val = eval(n->mid);
        } else { /* TYPE_STR */
            char* val;

            if (n->mid->nodetype == 'S') {
                val = n->mid->name;
            } else if (n->mid->nodetype == 'I') {
                Var* v2 = find_var(n->mid->name);
                if (!v2 || v2->type != TYPE_STR || !v2->initialized)
                    error("invalid string initializer");
                val = v2->str_val;
            } else {
                error("invalid string initializer");
            }

            free(v->str_val);
            v->str_val = strdup(val);
        }

        v->initialized = 1;
    }

    else {
        error("invalid declaration node");
    }
}

void exec_decl_list(Node* n, VarType declared_type) {
    if (!n)
        return;

    if (n->nodetype == ',') {
        exec_decl_list(n->left, declared_type);
        exec_decl_list(n->right, declared_type);
    } else {
        exec_decl_single(n, declared_type);
    }
}

/* ============================================================
   EXECUTION
============================================================ */

void exec(Node* n) {
    if (!n)
        return;

    switch (n->nodetype) {
        case ';':
            exec(n->left);
            exec(n->right);
            break;

        case 'D': {
            VarType declared_type =
                (n->left->nodetype == 'i') ? TYPE_INT : TYPE_STR;
            exec_decl_list(n->mid, declared_type);
            break;
        }

        case 'A': {
            Var* v = find_var(n->left->name);
            if (!v)
                error("assignment to undeclared variable");

            if (v->type == TYPE_STR) {
                if (n->mid->nodetype == 'S') {
                    set_var_str(v->name, n->mid->name);
                } else if (n->mid->nodetype == 'I') {
                    Var* v2 = find_var(n->mid->name);
                    if (!v2 || v2->type != TYPE_STR || !v2->initialized)
                        error("invalid string assignment");
                    set_var_str(v->name, v2->str_val);
                } else {
                    error("invalid string assignment");
                }
            } else { /* TYPE_INT */
                if (n->mid->nodetype == 'S')
                    error("cannot assign string to int variable");
                set_var_int(v->name, eval(n->mid));
            }
            break;
        }

        case 'O':
            exec_out_args(n->left);
            printf("\n");
            break;

        default:
            /* Expression-only statements */
            if (n->nodetype == '+' || n->nodetype == '-' ||
                n->nodetype == '*' || n->nodetype == '/' ||
                n->nodetype == '~') {
                eval(n);
            } else {
                error("unknown statement");
            }
            break;
    }
}

/* ============================================================
   DEBUG
============================================================ */

void print_ast(Node* n) {
    if (!n)
        return;

    printf("(%c) ", n->nodetype);
    print_ast(n->left);
    print_ast(n->mid);
    print_ast(n->right);
}
