[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=23069054)
# Prácticas 6 y 7: traducción de expresiones aritméticas a JavaScript

Las prácticas 6 y 7 comparten el mismo objetivo final, pero cada una de ellas se centra en un tipo de parser diferente. En la práctica 6 se pide implementar un parser ascendente (LR) usando Jison, mientras que en la práctica 7 se pide implementar un parser descendente recursivo (LL) a mano.

## Práctica 6

Descripción de la Práctica de laboratorio #6. Análisis Sintáctico ascendente (LR):

https://campusvirtual.ull.es/2526/ingenieriaytecnologia/mod/resource/view.php?id=32493

## Práctica 7

Descripción de la Práctica de laboratorio #7. Análisis Sintáctico descendente (LL):

https://campusvirtual.ull.es/2526/ingenieriaytecnologia/mod/resource/view.php?id=32490

## Instalación de dependencias

El [package.json](package.json) proveído con este repo utiliza las versiones  `@ull-esit-pl/jison` y `@ull-esit-pl/jison-lex` de Jison y Jison-Lex que se encuentran publicadas por los profesores 
en el registro  npm (*npm registry*) GitHub Packages.
Para instalar estas dos dependencias de este proyecto, es necesario 

1. Establecer que el scope `@ull-esit-pl` se resuelva al registro de GitHub Packages y a la organización `ULL-ESIT-PL`. Para ello, puedes ejecutar el siguiente comando en la terminal:

    ```console
    npm config set @ull-esit-pl:registry https://npm.pkg.github.com
    ```
    O bien especificar el `registry` en el comando de instalación:

    ```console
    npm install @ull-esit-pl/jison --registry=https://npm.pkg.github.com
    ```

  De todos modos, este repo ya dispone de un fichero `.npmrc` con esta configuración:

   ```console
    ✗ cat .npmrc
    # Configure npm to use GitHub Packages for @ull-esit-pl scope
    @ull-esit-pl:registry=https://npm.pkg.github.com
    # See the .env file for the actual token value
    //npm.pkg.github.com/:_authToken=${NODE_AUTH_TOKEN}%
   ```

2. GitHub Registry requiere de autenticación de usuario para la instalación y publicación de paquetes. 
   Debes configurar la variable de entorno `NODE_AUTH_TOKEN` con un token de GitHub que tenga el permiso `read:packages`. Puedes crear tu token en https://github.com/settings/tokens. La variable de entorno `NODE_AUTH_TOKEN` se usa para autenticar npm contra un registry privado sin tener que guardar el token directamente en el `.npmrc`.


## Estructura del repositorio template para las prácticas 6 y 7

Se omiten las carpetas `node_modules`, `examples` y `__tests__/fixtures`:

```
 ✗ tree -I 'node_modules|examples|fixtures'
.
├── bin
│   └── calc2js.js
├── dist
├── package.json
├── package-lock.json
├── README.md
├── src
│   ├── bottom-up
│   │   ├── grammar.jison
│   │   └── lexer.l
│   ├── common
│   │   ├── ast-build.js
│   │   ├── run.js
│   │   ├── support-lib.js
│   │   ├── template.js.template
│   │   └── transpile.js
│   └── top-down
│       ├── mparser.js
│       └── mscanner.js
└── __tests__
    └── test.js
```

## Scripts disponibles

```
 npm run 
Lifecycle scripts included in @ull-esit-pl/06-07-parsers-estree-solution@1.1.0:
  test
    npm run testlr && npm run testll
available via `npm run`:
  testlr
    npm run buildlr && PARSER_IMPL=lr jest __tests__/test.js
  testll
    npm run buildll && PARSER_IMPL=ll jest __tests__/test.js
  lrr1
    npm run buildlr && ./bin/calc2js.js run examples/test1.calc 
  lrt1
    npm run buildlr && ./bin/calc2js.js transpile -v examples/test1.calc
  llr1
    npm run buildll && ./bin/calc2js.js run examples/test1.calc 
  llt1
    npm run buildll && ./bin/calc2js.js transpile -v examples/test1.calc
  buildlr
    jison src/bottom-up/grammar.jison src/bottom-up/lexer.l -o dist/parser.js
  buildll
    cp src/top-down/mparser.js dist/parser.js
```

## Ayuda del comando `calc2js`

El comando `calc2js` es el programa que se encarga de transpilar el código de entrada de nuestra calculadora a JavaScript. Este programa tiene dos comandos principales: `transpile` y `run`. El comando `transpile` transpila el código de entrada a JavaScript, mientras que el comando `run` transpila el código de entrada y luego ejecuta el código JavaScript resultante.

```console
 ✗ bin/calc2js.mjs -h                         
Usage: calc2js [options] [command]

Options:
  -V, --version                   output the version number
  -h, --help                      display help for command

Commands:
  transpile [options] <filename>  transpiles the input to JavaScript
  run [options] <filename>        transpiles and run the resulting JS code
  help [command]                  display help for command
```

Esta es la ayuda del comando `transpile`:

```console
 ✗ bin/calc2js.mjs transpile -h
Usage: calc2js transpile [options] <filename>

transpiles the input to JavaScript

Arguments:
  filename                 file with the original code

Options:
  -o, --output <filename>  file in which to write the output
  -v --verbose             show the generated code
  -a --ast                 show the AST
  -h, --help               display help for command
```
Y esta es la ayuda del comando `run`:

```console
 ✗ bin/calc2js.mjs run -h      
Usage: calc2js run [options] <filename>

transpiles and run the resulting JS code

Arguments:
  filename      file with the original code

Options:
  -v --verbose  show the generated code
  -h, --help    display help for command
```

## Objetivos comunes a ambas prácticas

El objetivo final de las prácticas 6 y 7  es escribir un programa que, al recibir como entrada una cadena con una secuencia de expresiones aritméticas de punto flotante, genere el código JavaScript  que lo implementa.
Tu objetivo es que, dado un fichero de entrada como este[^1]:

[^1]: El `%` al final del `cat` no es un carácter real, es la forma de representar en la shell el símbolo de fin de archivo (EOF).
```console
✗ cat examples/test1.calc 
3   ! 

- 

1%  
```
al ejecutar el transpilador en `bin/calc2js` cuyo código es proveído en el template, debemos  obtener un código JavaScript similar a este:

```console
 ✗ bin/calc2js.js transpile -v examples/test1.calc 
const { factorial } = require("/Users/casianorodriguezleon/campus-virtual/2526/pl2526/practicas/06-jison-estree/p6-jison-estree-solution/src/support-lib.js");
console.log(factorial(3) - 1);
```
La estrategia para hacer esta práctica consiste en hacer que las acciones semánticas
asociadas a las reglas de la gramática produzcan un AST compatible con los del [
parser espree](https://github.com/eslint/espree) para a continuación aprovechar `Escodegen` para 
que recorra el árbol genere el código JavaScript correspondiente.

Nótese que el programa generado importa una función `factorial` de un módulo `support-lib.js` que se encuentra en la carpeta `src/common` del proyecto. Este módulo se importa en el código generado, el cual se construye 

1. Determinando qué funciones de soporte se necesitan para ejecutar el programa visitando los nodos de llamada del AST con `Estraverse` 
2. Usando `Escodegen` para generar el JS a partir del árbol
3. Rellenando si es necesario el template en `src/common/template.js.template` con los parámetros necesarios. 

Usando un pipe de unix podemos ejecutar el código:

```console
 ✗ bin/calc2js.mjs transpile -v examples/test1.calc | node -
5
```
o bien:

```console
 ✗ bin/calc2js.js run examples/test1.calc 
5
```


## Pruebas

El script `npm testlr` compila la gramática ejecuta una serie de pruebas para el analizador sintáctico ascendente (LR) implementado con Jison:

```
 ✗ npm run testlr

> @ull-esit-pl/06-07-parsers-estree-solution@1.1.0 testlr
> npm run buildlr && PARSER_IMPL=lr jest __tests__/test.js
 PASS  __tests__/test.js
  Tests running for the Bottom Up (LR) compiler
    ✓ evaluates left-associative subtraction (13 ms)
    ✓ respects factorial precedence before subtraction (4 ms)
    ✓ handles unary minus on literals (1 ms)
    ✓ handles power and factorial (2 ms)
    ✓ injects helper functions only as needed (3 ms)
    ✓ throws an error (49 ms)

Test Suites: 1 passed, 1 total
Tests:       6 passed, 6 total
Snapshots:   0 total
Time:        0.601 s, estimated 1 s
Ran all test suites matching __tests__/test.js.
```

## Ejercicio

¿Sería capaz de generar el código JavaScript a partir del árbol de sintaxis abstracta (AST) sin usar `Escodegen`? Para ello, podrías usar `Estraverse` para recorrer el AST y generar el código JavaScript a medida que visitas cada nodo. 

## Referencias

* [Authenticating to GitHub Packages](https://docs.github.com/en/packages/learn-github-packages/introduction-to-github-packages#authenticating-to-github-packages)
* Consulta la [Práctica de laboratorio #6. Análisis Sintáctico ascendente (LR) ArchivoPDF](https://campusvirtual.ull.es/2526/ingenieriaytecnologia/mod/resource/view.php?id=32490) en el campus virtual.
* [Repo ULL-ESIT-GRADOII-PL/esprima-pegjs-jsconfeu-talk](https://github.com/ULL-ESIT-GRADOII-PL/esprima-pegjs-jsconfeu-talk)
* [crguezl/hello-jison](https://github.com/crguezl/hello-jison)
* [Espree](https://github.com/eslint/espree)
  * [Opciones para los métodos parse y tokenize](https://github.com/eslint/espree#options)
* <a href="https://astexplorer.net/#/gist/2654e7d3da0fc03f165cc65087c387f2/88faebe14dd01d11c3f547e1d3a8ddb308a6a6d8" target="_blank">Demo en astexplorer.net</a>
* [idgrep.js](https://github.com/ULL-ESIT-GRADOII-PL/esprima-pegjs-jsconfeu-talk/tree/master/examples/idgrep)
* [Práctica del curso 24/25 arith2js](https://apuntes-pl.vercel.app/labs/arith2js) (Introducción a Jison y Espree)
* npm package [compact-js-ast](https://www.npmjs.com/package/compact-js-ast)
* npm package [jlex](https://www.npmjs.com/package/jlex)

