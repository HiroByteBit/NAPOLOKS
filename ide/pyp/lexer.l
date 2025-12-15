%{
#include <stdio.h>
#include <stdlib.h>    
#include <string.h>    
#include "parser.tab.h"  

char* strdup(const char* s) {
    char* p = malloc(strlen(s) + 1);
    if (p) strcpy(p, s);
    return p;
}
%}

%option noyywrap
%option yylineno
%option nounput
%option noinput

COMMENT         "//"[^\n]*
DIGIT           [0-9]
LETTER          [a-zA-Z]
ID              {LETTER}({LETTER}|{DIGIT})*
NUMBER          {DIGIT}+

%%

"int"       { return INT; }
"str"       { return STR; }
"out"       { return OUT; }

":"         { return COLON; }
"="         { return ASSIGN; }
"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MUL; }
"/"         { return DIV; }
"("         { return LPAREN; }
")"         { return RPAREN; }
","         { return COMMA; }
";"         { return SEMI; }

{ID}        {yylval.str = strdup(yytext); return ID;}
{NUMBER}    {yylval.num = atoi(yytext); return NUMBER;}
            




(\"([^"\\]|\\.)*\"|'([^'\\]|\\.)*')  {
    
    yytext[yyleng-1] = '\0';  
    char* raw = yytext + 1;     

    char* s = malloc(strlen(raw)+1);
    char* p = s;
    while (*raw) {
        if (*raw == '\\') {
            raw++;
            switch (*raw) {
                case 'n': *p++ = '\n'; break;
                case 't': *p++ = '\t'; break;
                case '\\': *p++ = '\\'; break;
                case '"': *p++ = '"'; break;
                case '\'': *p++ = '\''; break;
                default: *p++ = *raw; break;
            }
        } else {
            *p++ = *raw;
        }
        raw++;
    }
    *p = '\0';
    yylval.str = s;
    return STRING;
}

[ \t\r\n]+   { }

. {
    fprintf(stderr, "Invalid character: %c (ASCII %d) at line %d\n",
            yytext[0], yytext[0], yylineno);
}
