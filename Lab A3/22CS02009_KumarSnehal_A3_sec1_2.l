%{
    #include <stdio.h>
    #define ERROR -1
%}

dot     \.
ipv4block   (0*(25[0-5]|2[0-4][0-9]|[1]?[0-9]?[0-9]))
whatiwant   {ipv4block}{dot}{ipv4block}{dot}{ipv4block}{dot}{ipv4block}

%%

{whatiwant} {return 1;}
.* {return 0;}

%%
int yywrap(void) {return -1;}
int main(){
    printf("Enter IPv4 Address: ");
    int ans = yylex();
    if (ans == 1)
        printf("Valid IPv4 Address\n");
    else if (ans == 0)
        printf("Not a Valid IPv4 Address\n");
    return 0;
}