%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "y.tab.h"
int line_num = 1;
%}

%option yylineno

digit   [0-9]
digits  {digit}+
letter  [a-zA-Z]
letters {letter}+
id      {letters}({letters}|{digit})*
ic      {digits}
fc      {digits}+\.{digits}+
str     \"([^\\\"]|\\.)*\"

ws      [ \t]+
newline (\r?\n)

%%

{ws}      { /* skip whitespace */ }
{newline} { line_num++; }

"prog"       { return PROG; }
"int"        { return INT; }
"float"      { return FLOAT; }
"end"        { return END; }
"if"         { return IF; }
"then"       { return THEN; }
"else"       { return ELSE; }
"while"      { return WHILE; }
"do"         { return DO; }
"print"      { return PRINT; }
"scan"       { return SCAN; }
"or"         { return OR; }
"and"        { return AND; }
"not"        { return NOT; }

":="         { return ASSIGNMENT; }
";"          { return SEMICOLON; }
"<"          { return LANG; }
">"          { return RANG; }
"="          { return EQUAL; }
"("          { return LPAR; }
")"          { return RPAR; }
"{"          { return LCURL; }
"}"          { return RCURL; }
"+"          { return PLUS; }
"-"          { return MINUS; }
"*"          { return MUL; }
"/"          { return DIV; }

{fc} { strcpy(yylval.str, yytext); return FC; }
{ic} { strcpy(yylval.str, yytext); return IC; }
{id} { strcpy(yylval.str, yytext); return ID; }
{str} { strcpy(yylval.str, yytext); return STR; }


.            { printf("Unknown character: '%s' at line %d\n", yytext, line_num); return 0; }

%%

int yywrap(void) { return 1; }
