%{
  const {
    toLoc,
    buildProgram,
    buildBlock,
    buildDecl,
    buildBasicType,
    buildArrayType,
    buildAssignmentStatement,
    buildIfStatement,
    buildWhileStatement,
    buildDoWhileStatement,
    buildBreakStatement,
    buildPrintStmt,
    buildMemberExpression,
    buildIdentifier,
    buildBinary,
    buildUnary,
    buildNumericLiteral,
    buildStringLiteral,
    buildBooleanLiteral
  } = require('./ast-builders.cjs');
%}

/* Operator precedence — lowest to highest */
%nonassoc NO_ELSE
%nonassoc ELSE
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right UMINUS '!'

%start program

%%

program
  : block EOF
      { return buildProgram([$1], @1); }
  ;

block
  : '{' decls stmts '}'
      { $$ = buildBlock($2.concat($3), @$); }
  ;

decls
  : decls decl
      { $$ = $1.concat($2); }
  | /* empty */
      { $$ = []; }
  ;

decl
  : type ID ';'
      { $$ = buildDecl($1, $2, @$); }
  ;

type
  : basic
      { $$ = buildBasicType($1); }
  | type '[' NUM ']'
      { $$ = buildArrayType($1, parseInt($3, 10), @$); } 
  ;

basic
  : INT    { $$ = 'int'; }
  | FLOAT  { $$ = 'float'; }
  | CHAR   { $$ = 'char'; }
  | BOOL   { $$ = 'bool'; }
  ;

stmts
  : stmts stmt
      { $$ = $1.concat([$2]); }
  | /* empty */
      { $$ = []; }
  ;

stmt
  : loc '=' bool ';'
      { $$ = buildAssignmentStatement($1, $3, @$, @2); }
  | IF '(' bool ')' stmt  %prec NO_ELSE
      { $$ = buildIfStatement($3, $5, null, @$); }
  | IF '(' bool ')' stmt ELSE stmt
      { $$ = buildIfStatement($3, $5, $7, @$); }
  | WHILE '(' bool ')' stmt
      { $$ = buildWhileStatement($3, $5, @$); }
  | DO stmt WHILE '(' bool ')' ';'
      { $$ = buildDoWhileStatement($2, $5, @$); }
  | BREAK ';'
      { $$ = buildBreakStatement(@$); }
  | PRINT '(' bool ')' ';'
      { $$ = buildPrintStmt($3, @$); }
  | block
      { $$ = $1; }
  | ';'
      { $$ = { type: 'EmptyStatement', loc: toLoc(@$) }; }
  ;

loc
  : loc '[' bool ']'
      { $$ = buildMemberExpression($1, $3, @$); }
  | ID
      { $$ = buildIdentifier($1, @$); }
  ;

bool
  : bool OR join
      { $$ = buildBinary('||', $1, $3, @$); }
  | join
      { $$ = $1; }
  ;

join
  : join AND equality
      { $$ = buildBinary('&&', $1, $3, @$); }
  | equality
      { $$ = $1; }
  ;

equality
  : equality EQ rel
      { $$ = buildBinary('===', $1, $3, @$); }
  | equality NE rel
      { $$ = buildBinary('!==', $1, $3, @$); }
  | rel
      { $$ = $1; }
  ;

rel
  : expr '<' expr
      { $$ = buildBinary('<', $1, $3, @$); }
  | expr LE expr
      { $$ = buildBinary('<=', $1, $3, @$); }
  | expr GE expr
      { $$ = buildBinary('>=', $1, $3, @$); }
  | expr '>' expr
      { $$ = buildBinary('>', $1, $3, @$); }
  | expr
      { $$ = $1; }
  ;

expr
  : expr '+' term
      { $$ = buildBinary('+', $1, $3, @$); }
  | expr '-' term
      { $$ = buildBinary('-', $1, $3, @$); }
  | term
      { $$ = $1; }
  ;

term
  : term '*' unary
      { $$ = buildBinary('*', $1, $3, @$); }
  | term '/' unary
      { $$ = buildBinary('/', $1, $3, @$); }
  | unary
      { $$ = $1; }
  ;

unary
  : '!' unary
      { $$ = buildUnary('!', $2, @$); }
  | '-' unary %prec UMINUS
      { $$ = buildUnary('-', $2, @$); }
  | factor
      { $$ = $1; }
  ;

factor
  : '(' bool ')'
      { $$ = $2; }
  | loc
      { $$ = $1; }
  | NUM
      { $$ = buildNumericLiteral(parseInt($1, 10), @$); }
  | REAL
      { $$ = buildNumericLiteral(parseFloat($1), @$); }
  | STRING
      { $$ = buildStringLiteral($1, @$); }
  | TRUE
      { $$ = buildBooleanLiteral(true, @$); }
  | FALSE
      { $$ = buildBooleanLiteral(false, @$); }
  ;

%%
