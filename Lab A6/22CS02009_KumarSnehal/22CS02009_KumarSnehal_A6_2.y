%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int yylex();
void yyerror(char *s);

#define MAX_TRANSITIONS 1000
#define MAX_LEN 100
char transitions[MAX_TRANSITIONS][MAX_LEN];
int trans_top = 0;

void push_trans(const char* s)
{
   if (trans_top < MAX_TRANSITIONS)
   {
   strncpy(transitions[trans_top++], s, MAX_LEN-1);
   transitions[trans_top-1][MAX_LEN-1] = '\0';
   }
}
%}

%start P
%token IC ID FC STR PLUS MINUS MUL DIV EQUAL LANG RANG LPAR RPAR LCURL RCURL ASSIGNMENT SEMICOLON AND ELSE END IF INT DO FLOAT CHAR BOOL NOT OR OUT START READ THEN WHILE

%%

P : START DL SL END { push_trans("P -> start DL SL end"); }
  ;

DL : D DL           { push_trans("DL -> D DL"); }
   | /*epsilon*/    { push_trans("DL -> epsilon"); }
   ;

D : TY VL SEMICOLON { push_trans("D -> TY VL ;"); }
  ;

TY : INT    { push_trans("TY -> int"); }
   | FLOAT  { push_trans("TY -> float"); }
   | CHAR   { push_trans("TY -> char"); }
   | BOOL   { push_trans("TY -> bool"); }
   ;

VL : ID VL  { push_trans("VL -> id VL"); }
   | ID     { push_trans("VL -> id"); }
   ;

SL : S SL           { push_trans("SL -> S SL"); }
   | /*epsilon*/    { push_trans("SL -> epsilon"); }
   ;

S : ES  { push_trans("S -> ES"); }
  | IS  { push_trans("S -> IS"); }
  | WS  { push_trans("S -> WS"); }
  | IOS { push_trans("S -> IOS"); }
  ;

ES : ID ASSIGNMENT E SEMICOLON { push_trans("ES -> id := E ;"); }
   ;

IS : IF BE THEN SL END          { push_trans("IS -> if BE then SL end"); }
   | IF BE THEN SL ELSE SL END  { push_trans("IS -> if BE then SL else SL end"); }
   ;

WS : WHILE BE DO SL END { push_trans("WS -> while BE do SL end"); }
   ;

IOS : OUT PE    { push_trans("IOS -> out PE"); }
    | READ ID   { push_trans("IOS -> read id"); }
    ;

PE : E      { push_trans("PE -> E"); }
   | STR    { push_trans("PE -> str"); }
   ;

BE : BE OR AE   { push_trans("BE -> BE or AE"); }
   | AE         { push_trans("BE -> AE"); }
   ;

AE : AE AND NE  { push_trans("AE -> AE and NE"); }
   | NE         { push_trans("AE -> NE"); }
   ;

NE : NOT NE         { push_trans("NE -> not NE"); }
   | LCURL BE RCURL { push_trans("NE -> { BE }"); }
   | RE             { push_trans("NE -> RE"); }
   ;

RE : E EQUAL E  { push_trans("RE -> E = E"); }
   | E LANG E   { push_trans("RE -> E < E"); }
   | E RANG E   { push_trans("RE -> E > E"); }
   ;

E : E PLUS T    { push_trans("E -> E + T"); }
  | E MINUS T   { push_trans("E -> E - T"); }
  | T           { push_trans("E -> T"); }
  ;

T : T MUL F { push_trans("T -> T * F"); }
  | T DIV F { push_trans("T -> T / F"); }
  | F       { push_trans("T -> F"); }
  ;

F : LPAR E RPAR { push_trans("F -> ( E )"); }
  | ID          { push_trans("F -> id"); }
  | IC          { push_trans("F -> ic"); }
  | FC          { push_trans("F -> fc"); }
  ;

%%

extern int yylex();
extern int yyparse();
extern int line_num;
extern FILE *yyin;

void yyerror(char *s)
{
   printf("Error: %s at line %d\n",s, line_num);
   exit(-1);
}

int main(int argc, char *argv[])
{
   if (argc < 2) {
      printf("Usage: %s <inputfile>\n", argv[0]);
      return 1;
   }
   yyin = fopen(argv[1], "r");
   if (!yyin) {
      perror("Error opening file");
      return 1;
   }

   FILE *fin = fopen(argv[1], "r");
   if (fin) {
      char buf[256];
      printf("Input file contents:\n");
      while (fgets(buf, sizeof(buf), fin)) {
         printf("%s", buf);
      }
      fclose(fin);
      printf("\n");
   }
   rewind(yyin);

   yyparse();
   fclose(yyin);
   for(int i = 0; i < trans_top; i++)
   {
      printf("%s\n", transitions[i]);
   }
   printf("Accepted\n");
   return 0;
}