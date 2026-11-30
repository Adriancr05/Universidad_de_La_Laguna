%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *s);
%}

%%

input:
    /* vacío */
  | input line
  ;

line:
    '\n'
  ;

%%

int main(void) {
    printf("Hello, World desde Bison!\n");
    yyparse();
    return 0;
}

int yylex(void) {
    return getchar();
}

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}
