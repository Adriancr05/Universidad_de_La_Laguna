%{
const { 
  L,
  buildLiteral, 
  buildBinaryExpression, 
  buildUnaryExpression,
  buildCallExpression,
  buildRoot
} = require('../src/common/ast-build.js');
%}


%token NUMBER
%token POW
%token EOF

%start L
%left '+' '-'
%left '*' '/'
%right POW
%nonassoc FACT
%nonassoc UMINUS

%%

L
  : E EOF
    { return buildRoot($1, { start: @1.start, end: @2.end }); }
  ;

E
  : E '+' E
    { $$ = buildBinaryExpression($1, $3, '+', { start: @1.start, end: @3.end }); }
  | E '-' E
    { $$ = buildBinaryExpression($1, $3, '-', { start: @1.start, end: @3.end }); }
  | E '*' E
    { $$ = buildBinaryExpression($1, $3, '*', { start: @1.start, end: @3.end }); }
  | E '/' E
    { $$ = buildBinaryExpression($1, $3, '/', { start: @1.start, end: @3.end }); }
  | E POW E
    { $$ = buildCallExpression("power", [$1,$3], { start: @1.start, end: @2.end }); }
  | E FACT
    { $$ = buildCallExpression("factorial", [$1], { start: @1.start, end: @2.end }); }
  | '-' E %prec UMINUS
    { $$ = buildUnaryExpression('-', $2, { start: @1.start, end: @2.end }); }
  | '(' E ')'
    { $$ = $2; }
  | NUMBER
    { $$ = buildLiteral(Number(yytext), { start: @1.start, end: @1.end }); }
  ;