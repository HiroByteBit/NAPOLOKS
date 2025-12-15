%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interpreter.h"
#include "node.h"
#include "semantics.h"
#include "symboltable.h"
#include "codegen.h"

void yyerror(const char *s);
int yylex(void);

extern FILE *yyin;
extern int yylineno;


Node* program_root = NULL;

Node* new_node(int type, Node* left, Node* mid, Node* right) {
    Node* node = malloc(sizeof(Node));
    node->nodetype = type;
    node->name = NULL;
    node->value = 0;
    node->left  = left;
    node->mid   = mid;
    node->right = right;
    return node;
}

Node* type_constructor(int type){return new_node(type, NULL, NULL, NULL); }

Node* new_id(char* s)       { Node* n = type_constructor('I'); n->name = s; return n; } 
Node* new_str(char* s)      { Node* n = type_constructor('S'); n->name = s; return n; } 
Node* new_num(int x)        { Node* n = type_constructor('N'); n->value = x; return n; }

Node* new_type_int()        { return type_constructor('i'); }
Node* new_type_str()        { return type_constructor('s'); }

%}  

/* --------------------- Bison declarations --------------------- */
%union {
    char* str;
    int  num;
    struct Node* node_ptr;
}

%token <str> ID STRING
%token <num> NUMBER
%token INT STR OUT COLON ASSIGN PLUS MINUS MUL DIV LPAREN RPAREN COMMA SEMI

%type <node_ptr> S StmtList Stmt DeclStmt AssignStmt OutStmt 
%type <node_ptr> Expr AddExpr MulExpr UnaryExpr Primary Type IdList InitOpt OutArgs OutArg



%start S

%%
S           : StmtList                  { program_root = $1; }

StmtList    : Stmt StmtList             { $$ = new_node(';', $1, NULL, $2); }
            | /* empty */               { $$ = NULL; }
            
          
Stmt        : DeclStmt                  { $$ = $1; }
            | Expr                      { $$ = $1; }
            | AssignStmt                { $$ = $1; }
            | OutStmt                   { $$ = $1; }
            | SEMI                      { $$ = NULL; }  /* Empty statement */


DeclStmt    : Type IdList SEMI          { $$ = new_node('D', $1, $2, NULL); }


IdList      : InitOpt                   { $$ = $1; }
            | InitOpt COMMA IdList      { $$ = new_node(',', $1, NULL, $3); }

InitOpt     : ID                        { $$ = new_id($1); }
            | ID ASSIGN Expr            { $$ = new_node('A', new_id($1), $3, NULL); }


//IdList      : InitOpt                   
//            | InitOpt COMMA IdList      { $$ = new_node(',', new_id($1), NULL, $3); }
//            | ID                        { $$ = new_id($1); }
//
//InitOpt     : ID ASSIGN Expr            { $$ = $2; }
//            | /* empty */               { $$ = NULL; }


AssignStmt  : ID ASSIGN Expr SEMI       { $$ = new_node('A', new_id($1), $3, NULL); }

OutStmt     : OUT COLON OutArgs SEMI    { $$ = new_node('O', $3, NULL, NULL); }

OutArgs     : OutArg COMMA OutArgs      { $$ = new_node(',', $1, NULL, $3); }
            | OutArg                    { $$ = $1; }
            | /* empty */               { $$ = NULL; }

OutArg      : Expr                      { $$ = $1; }
            | STRING                    { $$ = new_str($1); }


Type        : INT                       { $$ = new_type_int(); }
            | STR                       { $$ = new_type_str(); }


Expr        : AddExpr                   { $$ = $1; }

AddExpr     : MulExpr                   { $$ = $1; }
            | AddExpr MINUS MulExpr     { $$ = new_node('-', $1, NULL, $3); }
            | AddExpr PLUS MulExpr      { $$ = new_node('+', $1, NULL, $3); }

MulExpr     : UnaryExpr                 { $$ = $1; }
            | MulExpr MUL UnaryExpr     { $$ = new_node('*', $1, NULL, $3); }
            | MulExpr DIV UnaryExpr     { $$ = new_node('/', $1, NULL, $3); }


UnaryExpr   : MINUS UnaryExpr           { $$ = new_node('~', $2, NULL, NULL); }
            | Primary                   { $$ = $1; }


Primary     : ID                        { $$ = new_id($1); }
            | NUMBER                    { $$ = new_num($1); }
            | STRING                    { $$ = new_str($1); }
            | LPAREN Expr RPAREN        { $$ = $2; }
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}

void collect_symbols(Node* n) {
    if (!n) return;

    switch (n->nodetype) {
        case ';':
            collect_symbols(n->left);
            collect_symbols(n->right);
            break;

        case 'D': {
            VarType type = (n->left->nodetype == 'i') ? TYPE_INT : TYPE_STR;
            Node* decl = n->mid;

            while (decl) {
                Node* id_node = (decl->nodetype == ',') ? decl->left : decl;
                if (id_node->nodetype == 'I') {
                    if (!find_var(id_node->name)) {
                        // Just add to symbol table, don't initialize
                        // We're in codegen mode, so we don't care about values
                        Var* var = &symtab[symcount++];
                        var->name = strdup(id_node->name);
                        var->type = type;
                        var->initialized = 0;  // NOT initialized
                        var->int_val = 0;
                        var->str_val = NULL;
                    }
                } else if (id_node->nodetype == 'A') {
                    if (!find_var(id_node->left->name)) {
                        // Same for initialized declarations
                        Var* var = &symtab[symcount++];
                        var->name = strdup(id_node->left->name);
                        var->type = type;
                        var->initialized = 0;  // NOT initialized
                        var->int_val = 0;
                        var->str_val = NULL;
                    }
                }
                decl = (decl->nodetype == ',') ? decl->right : NULL;
            }
            break;
        }

        default:
            collect_symbols(n->left);
            collect_symbols(n->mid);
            collect_symbols(n->right);
            break;
    }
}


int main(int argc, char** argv) {
    st_init();
    if (argc > 1) yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 1; }
    if (yyparse() != 0) return 1;

    // Run semantics check before execution
    sem_check(program_root);


    collect_symbols(program_root);

    codegen_init("MIPS64.s");      // open file, write .data section
    codegen(program_root);           // walk AST and generate instructions
    codegen_finish();                // close file

    // Execute AST
    if (program_root) exec(program_root);
    return 0;
}
