%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "y.tab.h"
%}

digit   [0-9]
digits  {digit}+
dot     \.

num  {digits}({dot}{digits})?
lpar    \(
rpar    \)
plus    \+
minus   \-
mul     \*
div     \/

%%

{num}   { yylval.value = atof(yytext); return NUM; }
{lpar}  { return LPAR; }
{rpar}  { return RPAR; }
{plus}  { return PLUS; }
{minus} { return MINUS; }
{mul}   { return MUL; }
{div}   { return DIV; }


[ ]*    { /* ignore whitespace */ }
\n      { return 0; }
.       { fprintf(stderr, "Unknown character: %s\n", yytext); }

%%

int yywrap(void) {return 1;}