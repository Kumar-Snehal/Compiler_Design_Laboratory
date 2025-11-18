%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
int yylex();
void yyerror(char *s);
%}

%union {
  double value;
}

%token <value> NUM
%token PLUS MINUS MUL DIV LPAR RPAR
%type <value> E T F
%start S

%%
S : E { printf("Result = %lf\n",$1); }
  ;

E : E PLUS T   { $$ = $1 + $3; }
  | E MINUS T  { $$ = $1 - $3; }
  | T          { $$ = $1; }
  ;

T : T MUL F    { $$ = $1 * $3; }
  | T DIV F    { if($3 == 0) { yyerror("Division by zero"); } else { $$ = $1 / $3; } }
  | F          { $$ = $1; }
  ;

F : LPAR E RPAR { $$ = $2; }
  | NUM         { $$ = $1; }
  ;

%%

extern int yylex();
extern int yyparse();

void yyerror(char *s)
{
  printf("Error: %s\n",s);
  exit(-1);
}

int main()
{
  printf("Enter Arithmetic Expression to Evaluate:\n");
  yyparse();
  printf("Parsing Completed.\n");
  return 0;
}