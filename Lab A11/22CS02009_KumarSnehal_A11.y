%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(const char *s);

typedef struct 
{
  char addr[32];
  char code[2048];
} Node;

int newTemp() 
{
  static int tempCount=0;
  tempCount++;
  return tempCount;
}

int newLabel() 
{
  static int labelCount=0;
  labelCount++;
  return labelCount;
}

%}

%union
{
  char str[32];
  struct{
    char addr[32];
    char code[2048];
  } node;
}

%left OR
%left AND
%left EQUAL LANG RANG
%left PLUS MINUS
%left MUL DIV

%start P
%token LPAR RPAR LCURL RCURL ASSIGNMENT SEMICOLON ELSE END IF INT DO FLOAT NOT PRINT PROG SCAN THEN WHILE

%token <str> ID IC FC STR
%type <node> SL S ES IS WS IOS PE BE AE NE RE E T F

%%

P : PROG DL SL END 
    { 
      FILE *fp;
      fp = fopen("IntermediateCode.txt", "w");
      if (fp == NULL)
      {
        printf("Error opening file!\n");
        return 1;
      }
      fprintf(fp,"%s",$3.code);
      printf("%s", $3.code); 
    }
  ;

DL : D DL
   | /* epsilon */
   ;

D : TY VL SEMICOLON
  ;

TY : INT
   | FLOAT
  ;

VL : ID VL
   | ID
  ;

SL : S SL { sprintf($$.code, "%s%s", $1.code, $2.code); }
   | /* epsilon */ { strcpy($$.code, ""); }
  ;

S : ES  { strcpy($$.code, $1.code); }
  | IS  { strcpy($$.code, $1.code); }
  | WS  { strcpy($$.code, $1.code); }
  | IOS { strcpy($$.code, $1.code); }
  ;

ES : ID ASSIGNMENT E SEMICOLON {
      sprintf($$.code, "%s%s = %s\n", $3.code, $1, $3.addr);
      strcpy($$.addr, $1);
    }
  ;

IS : IF BE THEN SL END 
    {
      int labelEnd = newLabel();
      sprintf($$.code, "%sifZ %s goto L%d\n%sL%d:\n",
              $2.code, $2.addr, labelEnd,
              $4.code, labelEnd);
    }
   | IF BE THEN SL ELSE SL END 
    {
      int labelElse = newLabel();
      int labelEnd = newLabel();
      sprintf($$.code, "%sifZ %s goto L%d\n%sgoto L%d\nL%d:\n%sL%d:\n",
                $2.code, $2.addr, labelElse,
                $4.code, labelEnd,
                labelElse, $6.code, labelEnd);
    }
  ;

WS : WHILE BE DO SL END
    {
      int labelStart = newLabel();
      int labelEnd = newLabel();
      sprintf($$.code, "L%d:\n%sifZ %s goto L%d\n%sgoto L%d\nL%d:\n",
              labelStart, $2.code, $2.addr, labelEnd,
              $4.code, labelStart, labelEnd);
    }
  ;

IOS : PRINT PE 
    { 
      sprintf($$.code, "%sprint %s\n", $2.code, $2.addr);
    }
    | SCAN ID 
    {
      sprintf($$.code, "scan %s\n", $2);
    }
  ;

PE : E 
    { 
      strcpy($$.code, $1.code); 
      strcpy($$.addr, $1.addr); 
    }
   | STR 
    { 
      strcpy($$.code, ""); 
      strcpy($$.addr, $1); 
    }
  ;

BE : BE OR AE 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s or %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
   | AE 
    {
      strcpy($$.code, $1.code);
      strcpy($$.addr, $1.addr);
    }
  ;

AE : AE AND NE 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s and %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
   | NE 
    {
      strcpy($$.code, $1.code);
      strcpy($$.addr, $1.addr);
    }
  ;

NE : NOT NE 
    {
      int temp = newTemp();
      sprintf($$.code, "%snot %s\nt%d = t%d\n", 
              $2.code, $2.addr, temp, temp);
      sprintf($$.addr, "t%d", temp);
    }
   | LCURL BE RCURL 
    {
      strcpy($$.code, $2.code);
      strcpy($$.addr, $2.addr);
    }
   | RE 
    {
      strcpy($$.code, $1.code);
      strcpy($$.addr, $1.addr);
    }
  ;

RE : E EQUAL E 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s == %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
   | E LANG E 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s < %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
   | E RANG E 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s > %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
  ;

E : E PLUS T 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s + %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
  | E MINUS T 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s - %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
  | T 
    {
      strcpy($$.code, $1.code);
      strcpy($$.addr, $1.addr);
    }
  ;

T : T MUL F 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s * %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
  | T DIV F 
    {
      int temp = newTemp();
      sprintf($$.code, "%s%st%d = %s / %s\n", 
              $1.code, $3.code, temp, $1.addr, $3.addr);
      sprintf($$.addr, "t%d", temp);
    }
  | F 
    {
      strcpy($$.code, $1.code);
      strcpy($$.addr, $1.addr);
    }
  ;

F : LPAR E RPAR 
    {
      strcpy($$.code, $2.code);
      strcpy($$.addr, $2.addr);
    }
  | ID 
    {
      strcpy($$.addr, $1);
      strcpy($$.code, "");
    }
  | IC 
    {
      strcpy($$.addr, $1);
      strcpy($$.code, "");
    }
  | FC 
    {
      strcpy($$.addr, $1);
      strcpy($$.code, "");
    }
  ;

%%

extern int yylex();
extern int line_num;
extern FILE *yyin;

void yyerror(const char *s)
{
    printf("Error: %s at line %d\n", s, line_num);
    exit(-1);
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }
    yyin = fopen(argv[1], "r");
    if(!yyin) {
        perror("Error opening file");
        return 1;
    }
    printf("===3 Address Intermediate Code===\n");
    yyparse();
    printf("===\tEND\t===\n");
    fclose(yyin);
    return 0;
}
