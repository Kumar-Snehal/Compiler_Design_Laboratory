%{
    #include <stdio.h>
    #define ERROR -1
%}

binary [01]*
whatiwant (0)*(1)(0)*(1)(0)*(1)(0)*(1){binary}

%%

{whatiwant} {return 1;}
{binary} {return 0;}
.* {return ERROR;}

%%

int yywrap(void) {return -1;}
int main(){
    printf("Enter binary string: ");
    int ans = yylex();
    if (ans == 1)
        printf("Binary string has >=4 1's\n");
    else if (ans == 0)
        printf("Binary string has <4 1's\n");
    else
        printf("Invalid input\n");
    return 0;
}