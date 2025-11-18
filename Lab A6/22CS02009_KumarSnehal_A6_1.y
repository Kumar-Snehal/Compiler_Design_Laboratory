%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int yylex();
void yyerror(char *s);
%}

%token NUM ID PLUS MINUS MUL DIV LPAR RPAR
%start E

%%

E : E PLUS T   { printf("E -> E PLUS T\n"); }
  | E MINUS T  { printf("E -> E MINUS T\n"); }
  | T          { printf("E -> T\n"); }
  ;

T : T MUL F    { printf("T -> T MUL F\n"); }
  | T DIV F    { printf("T -> T DIV F\n"); }
  | F          { printf("T -> F\n"); }
  ;

F : LPAR E RPAR { printf("F -> ( E )\n"); }
  | NUM         { printf("F -> NUM\n"); }
  | ID          { printf("F -> ID\n"); }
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
  printf("Enter Input:\n");
  yyparse();
  printf("Accepted\n");
  return 0;
}