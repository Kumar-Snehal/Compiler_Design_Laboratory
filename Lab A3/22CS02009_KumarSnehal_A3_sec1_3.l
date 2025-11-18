%{
    #include <stdio.h>
    #define ERROR -1
%}

letters [a-zA-Z]
digits [0-9]
strings ({letters}|{digits})*
whatiwant c{strings}r

%%

{whatiwant} {return 1;}
.* {return 0;}

%%
int yywrap(void) {return -1;}
int main(){
    printf("Enter string: ");
    int ans = yylex();
    if (ans == 1)
        printf("%s: String starts with c and ends with r\n",yytext);
    else if (ans == 0)
        printf("%s: Not c(.)*r\n",yytext);
    return 0;
}