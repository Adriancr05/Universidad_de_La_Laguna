# Procesadores de Lenguajes

| **Curso**        | 3º · 2º cuatrimestre · 2025/2026                     |
| ---------------- | ---------------------------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria · Itinerario de Computación     |
| **Departamento** | Ingeniería Informática y de Sistemas                 |

Asignatura sobre cómo se construye un compilador, fase a fase: análisis léxico, sintáctico y semántico, y generación de código. Continúa la teoría de lenguajes formales de [Computabilidad y Algoritmia](../../2º%20curso/Computabilidad%20y%20Algoritmia) y la lleva a la práctica con **Node.js** y el generador de analizadores **Jison**.

Las prácticas van de lo pequeño a lo grande. Primero se traducen expresiones aritméticas a JavaScript con un analizador ascendente y otro descendente. Después se construye, práctica a práctica, **`drg2js`**: un compilador completo para **Drago**, un lenguaje imperativo basado en el del *Dragon Book* (Aho, Lam, Sethi y Ullman), que acaba generando **LLVM IR**.

## Temario

| Tema | Contenido |
|------|-----------|
| 0. Introducción | Estructura de un compilador, intérpretes y traductores. |
| 1. Definición y diseño de lenguajes | Gramáticas, sintaxis y semántica de los lenguajes de programación. |
| 2. Análisis léxico | Tokens, expresiones regulares y generadores de analizadores léxicos (**Flex**, Jison-Lex). |
| 3. Análisis sintáctico | Análisis **descendente** (LL, descenso recursivo) y **ascendente** (LR, LALR), con **Bison** y **Jison**. Traducción dirigida por la sintaxis. |
| 4. Análisis semántico | Árbol sintáctico abstracto (AST), **tablas de símbolos y ámbitos**, **sistemas de tipos** y comprobación de tipos. |
| 5. Generación y optimización de código | Código intermedio, generación de código y tratamiento de errores. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Elaboración de informes](1%20-%20Elaboraci%C3%B3n%20de%20Informes) | Informe en Markdown sobre lenguajes de programación y procesadores de lenguaje: compiladores, intérpretes, compiladores híbridos y transpiladores. |
| 2 | [Metodología de desarrollo](2%20-%20Metodolog%C3%ADa%20de%20Desarrollo) | Primer analizador con **Flex** y **Bison** (`hello.l`, `hello.y`) en GitHub Codespaces. |
| 3 | [Entorno de desarrollo](3%20-%20Entorno%20de%20Desarrollo) | Entorno de Node.js en la máquina virtual de la ULL y primer proyecto con **Jison**. |
| 4 | [Traducción dirigida por la sintaxis I](4%20-%20Traducci%C3%B3n%20Dirigida%20por%20la%20Sintaxis) | Calculadora con Jison: preguntas sobre el analizador léxico y ampliación con comentarios `//`, números en punto flotante y tests con Jest. |
| 5 | [Traducción dirigida por la sintaxis II](5%20-%20Traducci%C3%B3n%20Dirigida%20por%20la%20Sintaxis) | Derivaciones, árboles de análisis y **precedencia y asociatividad** de operadores (`2 ** 3 ** 2`). |
| 6 | [Expresiones a JavaScript (LR)](6%20-%20Traducci%C3%B3n%20de%20Expresiones%20Aritm%C3%A9ticas%20a%20JavaScript%20%28LR%29) | Traductor de expresiones aritméticas a JavaScript con un analizador **ascendente** generado con Jison. |
| 7 | [Expresiones a JavaScript (LL)](7%20-%20Traducci%C3%B3n%20de%20Expresiones%20Aritm%C3%A9ticas%20a%20JavaScript%20%28LL%29) | El mismo traductor con un analizador **descendente recursivo** escrito a mano. |
| 8 | [Drago: lexer y parser](8%20-%20Drago%20%28Lexer%20-%20Parser%29) | Analizador léxico y sintáctico de Drago y generación de un **AST de Babel** con la posición de cada nodo. |
| 9 | [Drago: generación de código y errores](9%20-%20Generaci%C3%B3n%20de%20C%C3%B3digo%20y%20Manipulaci%C3%B3n%20de%20Errores) | Generación de JavaScript, errores en tiempo de ejecución y **source maps**, para que los errores apunten a la línea del programa Drago. |
| 10 | [Drago: análisis de ámbito](10%20-%20Scope%20Analysis) | **Tablas de símbolos** anidadas: uso de variables no declaradas, dobles declaraciones y `break` fuera de un bucle. |
| 11 | [Drago: comprobación de tipos](11%20-%20Type%20Checking) | **Sistema de tipos** (`int`, `real`, `bool`, `char`, `array(I, T)`) con el patrón *visitor*, para que Drago sea fuertemente tipado. |
| 12 | [Drago: LLVM IR](12%20-%20LLVM%20IR) | Generación de **LLVM IR** en lugar de JavaScript, ejecutable con `lli` o compilable a código nativo con `llc`. |

## Proyecto destacado

### 🐉 `drg2js`: un compilador para Drago (Prácticas 8 a 12)

Cada práctica añade una fase al mismo compilador:

```
programa.drg ─► léxico ─► sintáctico ─► AST ─► ámbitos ─► tipos ─► JavaScript + source map   (P8-P11)
  (Jison)        (Jison)    (Babel)     (P10)    (P11)  └─► LLVM IR ─► lli / llc               (P12)
```

Drago es un lenguaje tipo C con bloques anidados, declaraciones tipadas, arrays multidimensionales, `while`, `do…while`, `if`, `break` y `print`. Algunos detalles de la implementación:
- **Análisis de ámbito:** tablas de símbolos anidadas con la regla del bloque más cercano.
- **Tipos:** el árbol se decora con el tipo de cada nodo, con la conversión implícita `int → float`.
- **LLVM IR:** una función `@main` con `alloca`, `getelementptr` para los arrays y llamadas a `printf` y `malloc` de la librería C.

Todas las fases tienen **tests con Jest**. Las cifras son de mis ejecuciones de `npm test`:

| Práctica | Tests |
|----------|------:|
| 8 - Lexer y parser | 8 |
| 9 - Generación de código y errores | 25 |
| 10 - Análisis de ámbito | 45 |
| 11 - Comprobación de tipos | 123 |
| 12 - LLVM IR (front-end) | 131 |

## Compilación y ejecución

Las prácticas 4 a 12 son proyectos de Node.js:

```bash
cd "11 - Type Checking"
npm install
npm run build                                   # genera el parser con Jison
npm test
node bin/drg2js.cjs examples/<programa>.drg     # traduce un programa Drago
```

- **Práctica 12:** los tests de ejecución del código LLVM necesitan tener instalado LLVM (`lli`).
- **Práctica 7:** necesita una carpeta `dist/` (`mkdir dist`) antes de `npm test`.

**Tecnologías:** JavaScript · Node.js · Jison · Flex · Bison · Babel · LLVM IR · Jest
