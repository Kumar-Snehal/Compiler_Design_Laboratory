%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "y.tab.h"
%}

digit   [0-9]
digits  {digit}+
letter  [a-zA-Z]
letters {letter}+

num     {digits}
id      {letters}({letters}|{digit})*
lpar    \(
rpar    \)
plus    \+
minus   \-
mul     \*
div     \/

%%

{num}   { return NUM; }
{id}    { return ID; }
{lpar}  { return LPAR; }
{rpar}  { return RPAR; }
{plus}  { return PLUS; }
{minus} { return MINUS; }
{mul}   { return MUL; }
{div}   { return DIV; }
[ ]*    {}
\n      { return 0; }
.       { /* ignore unknown characters */ }

%%

int yywrap(void) {return 1;}