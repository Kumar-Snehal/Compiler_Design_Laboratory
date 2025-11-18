%{
    #include <stdio.h>
%}

dot     \.
delim   [ \t\n]
ws      {delim}+
digit   [0-9]
digits  {digit}+
number  {digits}({dot}{digits})?(E[+-]?{digits})?
letter  [a-zA-Z]
id      {letter}({letter}|{digit})*
if      if
then    then
else    else
le      <=
ge      >=
lt      <
gt      >
eq      =
ne      <>
relop   {le}|{ge}|{lt}|{gt}|{eq}|{ne}

%%

{ws}    { /* do nothing */ }
{if}    { printf("( IF, )\n");}
{then}  { printf("( THEN, )\n");}
{else}  { printf("( ELSE, )\n");}
{number} { printf("( NUMBER, %s )\n", yytext);}
{relop}    { printf("( RELOP, %s )\n", yytext);}
{id}    { printf("( ID, %s )\n", yytext);}
.   { printf("Unknown character: %s\n", yytext); }

%%

int yywrap(void) { return 1; }

int main() {
    printf("Enter input (Ctrl+C to end):\n");
    while(yylex()){
    }
    return 0;
}