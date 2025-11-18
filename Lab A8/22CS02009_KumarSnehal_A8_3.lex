%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "y.tab.h"
%}

digit   [0-9]
digits  {digit}+
dot     \.

simnum  {digits}({dot}{digits})?
num     {simnum}([Ee][+-]?{simnum})?
lpar    \(
rpar    \)
plus    \+
minus   \-
mul     \*
div     \/
mod     \%
pow     \^
log     log
sin     sin
cos     cos
tan     tan

%%

{num}   { yylval.value = atof(yytext); return NUM; }
{lpar}  { return LPAR; }
{rpar}  { return RPAR; }
{plus}  { return PLUS; }
{minus} { return MINUS; }
{mul}   { return MUL; }
{div}   { return DIV; }
{mod}   { return MOD; }
{pow}   { return POW; }
{log}   { return LOG; }
{sin}   { return SIN; }
{cos}   { return COS; }
{tan}   { return TAN; }


[ ]*    { /* ignore whitespace */ }
\n      { return 0; }
.       { fprintf(stderr, "Unknown character: %s\n", yytext); }

%%

int yywrap(void) {return 1;}