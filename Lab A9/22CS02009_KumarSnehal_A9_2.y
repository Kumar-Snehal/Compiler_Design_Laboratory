%{
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
int yylex();
void yyerror(char *s);

typedef struct TreeNode{
  int index;
  bool leaf;
  double val;
  char op;
  struct TreeNode* left;
  struct TreeNode* right;
} TreeNode;

typedef struct TreeNodeMap
{
  TreeNode* node;
  struct TreeNodeMap* next;
} TreeNodeMap;

TreeNodeMap* map = NULL;

bool compareNodes(TreeNode* a, TreeNode* b)
{
    if (a->leaf != b->leaf)
        return false;
    if (a->leaf)
        return fabs(a->val - b->val) < 1e-9;
    else
        return (a->op == b->op) &&
               compareNodes(a->left, b->left) &&
               compareNodes(a->right, b->right);
}

TreeNode* findInMap(TreeNode* key)
{
    TreeNodeMap* current = map;
    while (current != NULL) {
        if (compareNodes(current->node, key)) {
            return current->node;
        }
        current = current->next;
    }
    return NULL;
}

void addToMap(TreeNode* node)
{
    TreeNodeMap* newEntry = (TreeNodeMap*) malloc(sizeof(TreeNodeMap));
    newEntry->node = node;
    newEntry->next = map;
    map = newEntry;
}

TreeNode* makeValNode(double val)
{
  static int nodeIndex = 0;
  TreeNode* node=(TreeNode*) malloc(sizeof(TreeNode));
  node->leaf=true;
  node->val=val;
  node->left=NULL;
  node->right=NULL;
  TreeNode* existingNode = findInMap(node);
  if (existingNode != NULL)
  {
    free(node);
    return existingNode;
  }
  node->index = nodeIndex++;
  addToMap(node);
  return node;
}

TreeNode* makeOpNode(char op,TreeNode* left,TreeNode* right)
{
  static int nodeIndex = 0;
  TreeNode* node=(TreeNode*) malloc(sizeof(TreeNode));
  node->leaf=false;
  node->op=op;
  node->left=left;
  node->right=right;
  TreeNode* existingNode = findInMap(node);
  if (existingNode != NULL)
  {
    free(node);
    return existingNode;
  }
  node->index = nodeIndex++;
  addToMap(node);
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

void printTripleRow(TreeNode* node)
{
  if(node->leaf)
    printf("L%d. %.0lf\n", node->index, node->val);
  else
    printf("O%d. (%c, %c%d, %c%d)\n", node->index, node->op, 
                                        node->left->leaf?'L':'O', node->left->index, 
                                        node->right->leaf?'L':'O', node->right->index);
}

void InorderPrint(TreeNodeMap* node,  bool leaf)
{
  if(node == NULL)
    return;
  InorderPrint(node->next, leaf);
  if(node->node->leaf == leaf)
    printTripleRow(node->node);
}

void printTreeDAG()
{
  printf("Leaf Nodes:\n");
  InorderPrint(map,true);
  printf("Operator Nodes:\n");
  InorderPrint(map,false);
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
  printf("\nDAG Representation (Triples):\n");
  printTreeDAG();
  return 0;
}