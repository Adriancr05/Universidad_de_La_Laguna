# Práctica 6 - Traducción de Expresiones Aritméticas a JavaScript

## 1. Implementar un analizador sintáctico ascendente siguiendo la especificación de la gramática de la sdd

### 1.1. El analizador léxico se ha de almacenar en el fichero `lexer.l`

```js
%{
%}

%%

\s+         { /* ignore whitespace */ }
[0-9]+      { return 'NUMBER';        }
"+"         { return '+';             }
"-"         { return '-';             }
"**"        { return 'POW';           }
"*"         { return '*';             }
"/"         { return '/';             }
"!"         { return 'FACT';          }
"↑"         { return 'POW';           }
"("         { return '(';             }
")"         { return ')';             }
<<EOF>>     { return 'EOF';           }
.           { return 'INVALID';       }

%%
```

## 1.2. La gramática se ha de ubicar en el fichero `grammar.jison``

```js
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
  | '-' E %prec UMINUS
    { $$ = buildUnaryExpression('-', $2, { start: @1.start, end: @2.end }); }
  | '(' E ')'
    { $$ = $2; }
  | NUMBER
    { $$ = buildLiteral(Number(yytext), { start: @1.start, end: @1.end }); }
  ;
```

### 1.3. La regla semántica para los nodos de los operadores ↑ y ! difieren del resto puesto que se han de implementar mediante funciones definidas por el usuario

```js
  | E POW E
    { $$ = buildCallExpression("power", [$1,$3], { start: @1.start, end: @2.end }); }
  | E FACT
    { $$ = buildCallExpression("factorial", [$1], { start: @1.start, end: @2.end }); }
```

## 2. Producir árboles sintácticos compatibles con Espree

Implementar en el fichero `ast-build.js` las funciones auxiliares que construyen los objetos json:

```js
function buildRoot(expression, loc) {
  return {
    type: "Program",
    loc,
    body: [
      {
        type: "ExpressionStatement",
        expression: {
          type: "CallExpression",
          callee: {
            type: "MemberExpression",
            object: { type: "Identifier", name: "console" },
            property: { type: "Identifier", name: "log" },
            computed: false
          },
          arguments: [expression]
        }
      }
    ],
    sourceType: "module"
  };
}

function buildLiteral(n, loc) {
  return {
    type: "Literal",
    loc,
    value: n,
    raw: n.toString()
  };
}

function buildBinaryExpression(left, right, operator, loc,) {
  return {
    type: "BinaryExpression",
    loc,
    operator: operator,
    left: left,
    right: right
  };
}

function buildUnaryExpression(operator, argument, loc) {
  return {
    type: "UnaryExpression",
    loc,
    operator: operator,
    prefix: true,
    argument: argument
  };
}


function buildCallExpression(functionName, args, loc) {
  return {
    type: "CallExpression",
    loc,
    callee: {
      type: "Identifier",
      name: functionName
    },
    arguments: args
  };
}
```

## 3. Implementar en el fichero support-lib.js las funciones que dan soporte a los operadores ↑ y !

```js
const power = (n,m) => Math.pow(n, m) 
const factorial = n => (n === 0) ? 1 : n * factorial(n - 1)

module.exports = {
  power,
  factorial,
};
```

## 4. Implementar en el fichero `transpile.js` la función `findUsedFunctions`

```js
const findUsedFunctions = function (ast) {
  const usedSupportFunctions = new Set();
  estraverse.traverse(ast, {
    enter: function (node, _ ) {
      if (node.type === "Identifier" && exportedSupportIdentifiers.includes(node.name)) {
        usedSupportFunctions.add(node.name)
      }
    },
  });
  return Array.from(usedSupportFunctions);
};
```

## 5. Implementar en el fichero `transpile.js` la función `generateCode`

```js
function generateCode(dependencies, ast) {
  const code = escodegen.generate(ast);

  if (dependencies.length === 0) return code;

  let root = __dirname;
  return renderFile(`${root}/template.js.template`, { root, code, dependencies });
}
```