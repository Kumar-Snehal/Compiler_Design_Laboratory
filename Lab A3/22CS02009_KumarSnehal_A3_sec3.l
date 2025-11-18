%{
    #include <stdio.h>
    #define ERROR -1
%}

digit       [0-9]
digits      {digit}+
number      ({digits}|{digits}(.)+)
integer     ([+-]?{number})
float       ({integer}\.{number})
characters  ('(.)')
strings     (\"(.)*\")
%%

{strings}       {return 1;}
{characters}    {return 2;}
{float}         {return 3;}
{integer}       {return 4;}
.*              {return 0;}  

%%
int yywrap(void) {return -1;}
int main(){
    printf("Enter C Input: ");
    int output=yylex();
    printf("%s: ",yytext);
    switch(output)
    {
        case 1:
            printf("String Constant\n");
            break;
        case 2:
            printf("Character Constant\n"); 
            break;
        case 3:
            printf("Float\n");
            break;
        case 4:
            printf("Integer\n");
            break;
        default:
            printf("Unexpected Input\n");
    }
    return 0;
}