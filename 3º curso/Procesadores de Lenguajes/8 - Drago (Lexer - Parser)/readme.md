# Práctica 8 - Drago: Lexer - Parser

**Asignatura:** Procesadores de Lenguajes  
**Universidad:** Universidad de La Laguna   
**Titulación:** Grado en Ingeniería Informática  
**Curso:** 2025/2026   
**Fecha:** 9 de abril de 2026

---

## Objetivo

El objetivo de esta práctica es diseñar e implementar `drg2js`, un transpilador que traduce programas escritos en **Drago** a **JavaScript** ejecutable. Drago es un lenguaje imperativo de tipo C simplificado, basado en el lenguaje del Apéndice A de la segunda edición del *Dragon Book* (Aho, Lam, Sethi & Ullman, 2006), al que se le han añadido una sentencia `print` y literales de cadena de texto.

A diferencia del compilador original del libro, que estaba escrito a mano en Java y generaba código de tres direcciones, este proyecto utiliza **Jison** para generar automáticamente el analizador léxico y el parser, y la librería **Babel** para producir JavaScript válido a partir de un AST (Abstract Syntax Tree). El código generado se puede ejecutar directamente sobre Node.js en una máquina virtual.

El transpilador debe cubrir los siguientes requisitos funcionales:

- Reconocer correctamente todos los elementos léxicos del lenguaje: identificadores, palabras reservadas, literales numéricos, de cadena y booleanos, operadores y comentarios.
- Analizar la gramática completa de Drago, incluyendo bloques anidados, declaraciones tipadas, arrays multidimensionales, control de flujo y expresiones con la precedencia correcta.
- Generar un AST compatible con Babel que incluya información de localización (línea y columna) en cada nodo.
- Inicializar automáticamente todas las variables y arrays al declararse, según su tipo.
- Traducir la sentencia `print` a `console.log` en el código JavaScript de salida.
- Reportar errores léxicos y sintácticos con su línea y columna exactas.

El desarrollo se organiza en ramas de Git sucesivas: `lexer`, `parser`, `ast` y `main`.

---

## Desarrollo

### 1. Analizador léxico (`grammar.l`)

El lexer está escrito en sintaxis Jison Flex. Su función es transformar el flujo de caracteres de entrada en una secuencia de tokens que el parser pueda consumir.

Se han definido las siguientes reglas:

- **Espacios y saltos de línea:** se ignoran sin producir token.
```
/* Whitespace and newlines */
\s+                         { /* skip whitespace */ }
```
- **Comentarios de bloque** (`/* ... */`) **y de línea** (`// ...`): se ignoran completamente.
```
/* Multi-line comments */
"/*"([^*]|\*+[^*/])*\*+"/"  { /* skip block comment */ }

/* Single-line comments */
"//"[^\n]*                  { /* skip line comment */ }
```
- **Literales reales** (p. ej. `3.14`): la regla se define antes que la de enteros para evitar que el punto decimal sea consumido como carácter separado.
```
/* Real numbers (must come before integers) */
[0-9]+"."[0-9]+             { return 'REAL'; }
```
- **Literales enteros** (`NUM`) y **de cadena** (`STRING`): las cadenas se delimitan con comillas simples y admiten secuencias de escape (`\'`, `\n`, `\t`, `\\`).
```
/* Integer numbers */
[0-9]+                      { return 'NUM'; }

/* String literals (single-quoted) */
\'([^\'\\]|\\.)*\'          { return 'STRING'; }
```
- **Identificadores y palabras reservadas:** se usa un `Map` de palabras clave. Si el lexema coincide, se devuelve el token correspondiente (`IF`, `WHILE`, `INT`, `PRINT`, etc.); en caso contrario se devuelve `ID`.
```
/* Identifiers and keywords */
[a-zA-Z_][a-zA-Z0-9_]*      {
                              const kw = keywords.get(yytext);
                              if (kw) return kw;
                              return 'ID';
                            }
```
- **Operadores de dos caracteres:** `<=`, `>=`, `==`, `!=`, `||`, `&&`, definidos antes que los de un carácter para que Jison los reconozca con preferencia.
```
/* Two-character operators */
"<="                        { return 'LE'; }
">="                        { return 'GE'; }
"=="                        { return 'EQ'; }
"!="                        { return 'NE'; }
"||"                        { return 'OR'; }
"&&"                        { return 'AND'; }
```
- **Tokens de un carácter:** `{`, `}`, `[`, `]`, `(`, `)`, `;`, `=`, `<`, `+`, `-`, `*`, `/`, `!`.
```
/* Single-character tokens */
"{"                         { return '{'; }
"}"                         { return '}'; }
"["                         { return '['; }
"]"                         { return ']'; }
"("                         { return '('; }
")"                         { return ')'; }
";"                         { return ';'; }
"="                         { return '='; }
"<"                         { return '<'; }
">"                         { return '>'; }
"+"                         { return '+'; }
"-"                         { return '-'; }
"*"                         { return '*'; }
"/"                         { return '/'; }
"!"                         { return '!'; }
```
- **EOF explícito:** necesario para que Jison termine el análisis correctamente.
```
/* End of file */
<<EOF>>                     { return 'EOF'; }
```
- **Carácter ilegal:** cualquier carácter no reconocido lanza un error con línea y columna.
```
/* Catch-all for any other character */
.                           { 
                              const loc = (yylloc?.first_line) ? ` at line ${yylloc.first_line}, column ${yylloc.first_column}` : '';
                              throw new Error('Illegal character: ' + yytext + loc); 
                            }
```

Las palabras reservadas gestionadas son: `if`, `else`, `while`, `do`, `break`, `true`, `false`, `int`, `float`, `char`, `bool` y `print`.

### 2. Analizador sintáctico (`grammar.jison`)

El parser es un analizador ascendente LALR(1) generado por Jison a partir de la gramática de la Figura 1 del enunciado. Los aspectos más relevantes de su implementación son:

**Precedencia de operadores.** Se declara explícitamente en la cabecera del fichero, de menor a mayor precedencia: `||`, `&&`, `==`/`!=`, operadores relacionales, suma y resta, producto y división, y operadores unarios (`-` y `!`). Esto coincide con la precedencia del lenguaje C, tal como exige la especificación.

```js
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
```

**Conflicto del `else` colgante.** La gramática es inherentemente ambigua en este punto. Se resuelve asignando al token `ELSE` mayor precedencia que al marcador `NO_ELSE`, de forma que cada `else` se asocia siempre con el `if` más cercano.

```js
%nonassoc NO_ELSE
%nonassoc ELSE
```

**Acciones semánticas.** Cada regla de producción invoca el constructor correspondiente del módulo `ast-builders.cjs`, pasando los atributos semánticos de los símbolos (`$1`, `$2`, ...) y la información de posición (`@$`, `@1`, ...). Esto mantiene la gramática limpia y desacopla la construcción del AST de la lógica del parser.

```js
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
```

### 3. Construcción del AST (`ast-builders.cjs`)

El módulo `ast-builders.cjs` contiene una función constructora por cada tipo de nodo del AST. Todos los nodos generados son compatibles con la especificación de Babel y llevan la propiedad `loc` con la posición en el fuente.

**Prefijo `$` en identificadores.** Para evitar colisiones con palabras reservadas o identificadores del propio JavaScript, todos los identificadores de Drago reciben el prefijo `$` al construirse el nodo `Identifier`. Así, la variable `i` de Drago se convierte en `$i` en el código generado.

```js
function buildIdentifier(name, loc) {
  return withLoc({
    type: 'Identifier',
    name: '$' + name
  }, loc);
}
```

**Inicialización automática de variables.** Al declararse una variable, se genera automáticamente un valor inicial según su tipo:

| Tipo Drago | Valor inicial JS |
|---|---|
| `int` | `0` |
| `float` | `0` |
| `bool` | `false` |
| `char` | `""` |
| `tipo[N]` | `Array.from({length: N}, () => <init>)` |

Para arrays multidimensionales, la construcción con `Array.from` se anida desde la dimensión más interna hasta la más externa. Por ejemplo, `float[10][10] a` produce:

```js
let $a = Array.from({length: 10}, () => Array.from({length: 10}, () => 0));
```

**Distinción entre `BinaryExpression` y `LogicalExpression`.** Los operadores `||` y `&&` generan nodos `LogicalExpression`, mientras que el resto de operadores binarios generan `BinaryExpression`, conforme a la especificación de Babel.

```js
function buildBinary(operator, left, right, loc) {
  const type = (operator === '||' || operator === '&&')
    ? 'LogicalExpression'
    : 'BinaryExpression';
  return withLoc({
    type: type,
    operator: operator,
    left: left,
    right: right
  }, loc);
}
```

**Optimización del menos unario.** Si el operando de `-` ya es un `NumericLiteral`, se genera directamente un literal con valor negativo en lugar de un nodo `UnaryExpression` envolvente.

```js
function buildUnary(operator, argument, loc) {
  if (operator === '-' && argument.type === 'NumericLiteral') {
    return buildNumericLiteral(-argument.value, loc);
  }
  return withLoc({
    type: 'UnaryExpression',
    operator: operator,
    argument: argument,
    prefix: true
  }, loc);
}
```

**Traducción de `print`.** La sentencia `print(expr)` se traduce a un nodo `CallExpression` sobre `console.log`, con `expr` como argumento.

```js
function buildPrintStmt(expression, loc) {
  return withLoc({
    type: 'ExpressionStatement',
    expression: withLoc({
      type: 'CallExpression',
      callee: withLoc({
        type: 'MemberExpression',
        object: buildSystemIdentifier('console', loc),
        property: buildSystemIdentifier('log', loc),
        computed: false,
        optional: null
      }, loc),
      arguments: [expression]
    }, loc)
  }, loc);
}
```

**Traducción de operadores de igualdad.** El operador `==` de Drago se traduce a `===` en JavaScript (igualdad estricta), y `!=` a `!==`.

La tabla siguiente resume los nodos generados:

| Constructor | Tipo de nodo Babel |
|---|---|
| `buildProgram` | `Program` |
| `buildBlock` | `BlockStatement` |
| `buildDecl` | `VariableDeclaration` + `VariableDeclarator` |
| `buildIdentifier` | `Identifier` (con prefijo `$`) |
| `buildBinary` | `BinaryExpression` / `LogicalExpression` |
| `buildUnary` | `UnaryExpression` |
| `buildNumericLiteral` | `NumericLiteral` |
| `buildStringLiteral` | `StringLiteral` |
| `buildBooleanLiteral` | `BooleanLiteral` |
| `buildMemberExpression` | `MemberExpression` (computed) |
| `buildAssignmentStatement` | `ExpressionStatement` + `AssignmentExpression` |
| `buildIfStatement` | `IfStatement` |
| `buildWhileStatement` | `WhileStatement` |
| `buildDoWhileStatement` | `DoWhileStatement` |
| `buildBreakStatement` | `BreakStatement` |
| `buildPrintStmt` | `ExpressionStatement` + `CallExpression` (`console.log`) |

### 4. Generación de código (`codegen.cjs`)

El módulo `codegen.cjs` recibe el AST producido por el parser y delega en `@babel/generator` para transformarlo en código JavaScript legible. Si el nodo raíz no es de tipo `File`, se envuelve automáticamente antes de llamar al generador. El resultado es un objeto `{ code: string }` con el JavaScript final listo para ser escrito a disco o ejecutado.

```js
function generateJavaScript(ast, options = {}, source = '', sourceFile = '') {
  if (!ast) {
    throw new Error('No AST provided to generateJavaScript');
  }
  
  const root = ast.type === 'File' ? ast : {
    type: 'File',
    program: ast,
    errors: []
  };

  const result = generate(
    root,
    {
      sourceMaps: false,
      retainLines: false,
      compact: false,
      ...options,
    },
    source
  );

  return { code: result.code };
}
```

### 5. Ejecución y CLI

El punto de entrada `bin/drg2js.cjs` orquesta todo el proceso y expone las siguientes opciones:

```
bin/drg2js.cjs [opciones] <fichero>

  -o, --output <fichero>   Ruta del fichero JS de salida (por defecto: <entrada>.js)
  -a, --ast                Escribe el AST en <salida>.ast.json
  -s, --sandbox            Ejecuta el JS generado en la sandbox de Node
  -v, --verbose            Activa el registro detallado
```

El módulo `sandbox-helpers.cjs` se encarga de ejecutar el código generado en una máquina virtual Node (`vm`) de forma aislada, e `io-helpers.cjs` gestiona la lectura del fuente y la escritura de los ficheros de salida.

### 6. Ejemplo de transpilación

**Entrada (`characters0drg`):**

```c
{
  char greeting;
  greeting = 'Hello, Drago!';
  print(greeting);
}
```

**Salida generada:**

```js
{
  let $greeting = "";
  $greeting = "Hello, Drago!";
  console.log($greeting);
}
```

---

## Conclusión

El desarrollo de `drg2js` ha permitido recorrer de forma práctica todas las etapas clásicas de un compilador: análisis léxico, análisis sintáctico, construcción del AST y generación de código. El uso de herramientas modernas como Jison y Babel ha simplificado las partes más mecánicas del proceso, permitiendo centrarse en los aspectos conceptualmente relevantes: el diseño de la gramática, la resolución de ambigüedades, la definición de la precedencia de operadores y la traducción semántica entre lenguajes.

Entre los puntos más destacables del proyecto cabe señalar los siguientes. La resolución del conflicto del `else` colgante mediante directivas de precedencia en Jison es una solución limpia que evita modificar la gramática. La estrategia de prefijado con `$` garantiza que no haya colisiones de nombres entre Drago y JavaScript sin necesidad de un entorno de tipos ni un paso de resolución de símbolos independiente. La inicialización automática de variables y arrays en el momento de la declaración hace que el código generado sea seguro frente a accesos a variables no inicializadas. Finalmente, la propagación de la información de localización a cada nodo del AST permite ofrecer mensajes de error precisos con línea y columna, lo que mejora notablemente la experiencia de depuración.

Como posibles líneas de mejora se podrían contemplar la comprobación de tipos en tiempo de compilación, la detección de variables no declaradas, la optimización de expresiones constantes en el AST o la generación de source maps para poder depurar el código Drago directamente desde las herramientas de desarrollo del navegador o de Node. Pero toda esto se abordará en las prácticas venideras.
