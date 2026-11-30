%{
  // Código JavaScript que se inserta en el parser console.log("Parser Hello cargado");
%}
%lex
%%
"hello"        return 'HELLO';
<<EOF>>        return 'EOF';
.              return 'INVALID';
/lex

%start input
%token HELLO
%%
input
  : HELLO EOF
    {
    console.log("Hello, world!");
    }
  ;
