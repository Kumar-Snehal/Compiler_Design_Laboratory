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

plus    \+
minus   \-
mul     \*
div     \/
equal   \=
lang    \<
rang    \>
lpar    \(
rpar    \)
lcurl   \{
rcurl   \}
assignment  \:=
semicolon   \;
and     and
else    else
end     end
if      if
int     int
do      do
float   float
char    char
bool    bool
not     not
or      or
out     out
start   start
read    read
then    then
while   while

ic      {digits}
id      {letters}({letters}|{digit})*
fc      {digits}+\.{digits}+
str      ("(.)*")

ws      [ \t]+
newline (\r?\n)

%%

{ws}      { /* skip whitespace */ }
{newline} { line_num++; }

{plus}  { return PLUS; }
{minus} { return MINUS; }
{mul}   { return MUL; }
{div}   { return DIV; }
{equal} { return EQUAL; }
{lang}  { return LANG; }
{rang}  { return RANG; }
{lpar}  { return LPAR; }
{rpar}  { return RPAR; }
{lcurl} { return LCURL; }
{rcurl} { return RCURL; }
{assignment} { return ASSIGNMENT; }
{semicolon} { return SEMICOLON; }
{and}   { return AND; }
{else}  { return ELSE; }
{end}   { return END; }
{if}    { return IF; }
{int}   { return INT; }
{do}    { return DO; }
{float} { return FLOAT; }
{char}  { return CHAR; }
{bool}  { return BOOL; }
{not}   { return NOT; }
{or}    { return OR; }
{out}   { return OUT; }
{start} { return START; }
{read}  { return READ; }
{then}  { return THEN; }
{while} { return WHILE; }

{ic}    { return IC; }
{id}    { return ID; }
{fc}    { return FC; }
{str}   { return STR; }

.       { printf("Unknown character: '%s' at line %d\n", yytext, line_num); return 0; }

%%

int yywrap(void) {return 1;}