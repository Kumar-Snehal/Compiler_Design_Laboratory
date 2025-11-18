%{
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
int yylex();
void yyerror(char *s);

typedef struct TreeNode{
  bool leaf;
  double val;
  char op;
  struct TreeNode* left;
  struct TreeNode* right;
} TreeNode;

TreeNode* makeValNode(double val)
{
  TreeNode* node=(TreeNode*) malloc(sizeof(TreeNode));
  node->leaf=true;
  node->val=val;
  node->left=NULL;
  node->right=NULL;
  return node;
}

TreeNode* makeOpNode(char op,TreeNode* left,TreeNode* right)
{
  TreeNode* node=(TreeNode*) malloc(sizeof(TreeNode));
  node->leaf=false;
  node->op=op;
  node->left=left;
  node->right=right;
  return node;
}

TreeNode* root = NULL;

void printIndent(int indent)
{
  for(int i = 0; i < indent; ++i)
    putchar(' ');
}

void printNode(TreeNode* node)
{
  if(node->leaf)
    printf("%.0lf", node->val);
  else
    printf("%c", node->op);
}

void printAST(TreeNode* node, int indent)
{
  if(!node)
    return;
  printAST(node->right, indent + 4);
  printIndent(indent);
  printNode(node);
  printf("\n");
  printAST(node->left, indent + 4);
}

%}

%union {
  double value;
  struct TreeNode* node;
}

%token <value> NUM
%token PLUS MINUS MUL DIV LPAR RPAR
%type <node> E T F
%start S

%%
S : E { root = $1; }
  ;

E : E PLUS T   { $$ = makeOpNode('+', $1, $3); }
  | E MINUS T  { $$ = makeOpNode('-', $1, $3); }
  | T          { $$ = $1; }
  ;

T : T MUL F    { $$ = makeOpNode('*', $1, $3); }
  | T DIV F    { $$ = makeOpNode('/', $1, $3); }
  | F          { $$ = $1; }
  ;

F : LPAR E RPAR { $$ = $2; }
  | NUM         { $$ = makeValNode($1); }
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
  printf("Enter Arithmetic Expression to Make AST:\n");
  yyparse();
  printf("Abstract Syntax Tree (AST) Rotated 90 Degrees:\n");
  printAST(root, 0);
  return 0;
}