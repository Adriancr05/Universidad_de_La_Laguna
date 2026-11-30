# Práctica 11 - Drago: Type Checking

**Asignatura:** Procesadores de Lenguajes\
**Universidad:** Universidad de La Laguna\
**Titulación:** Grado en Ingeniería Informática\
**Curso:** 2025/2026\
**Fecha:** 7 de mayo de 2026

---

## Objetivo

El objetivo de esta práctica es extender el transpilador `drg2js` del lenguaje Drago con un sistema de comprobación de tipos (*type checking*) como parte del análisis semántico. El sistema debe garantizar que el lenguaje Drago sea fuertemente tipado (*strongly typed*), de forma que no puedan producirse errores de tipo en tiempo de ejecución una vez superada la fase de análisis estático.

Para ello se ha de definir un sistema de tipos que incluya los tipos básicos `int`, `real`, `bool` y `char`, así como el constructor de tipos `array(I, T)`, los tipos especiales `typeError` y `empty`, y las reglas de comprobación para todos los operadores y sentencias del lenguaje. La implementación sigue el patrón de diseño *visitor pattern* sobre el AST generado por la fase de análisis de ámbito, decorando cada nodo con la información de tipo inferida.

---

## Desarrollo

### Arquitectura general

La comprobación de tipos se integra en el transpilador como una nueva fase situada entre el análisis de ámbito y la generación de código. La fase recibe el AST decorado con información de ámbito y produce un AST decorado también con información de tipo (propiedad `_type` en cada nodo expresión), además de una lista de errores de tipo almacenada en `ast._typeErrors`.

El recorrido del árbol se realiza en modo *post-order* (usando el hook `exit` de `@babel/traverse`), lo que garantiza que los nodos hijos ya tienen su tipo calculado cuando se procesa el nodo padre. Se usa la opción `noScope: true` para no interferir con el modelo de ámbito propio de Drago.

### `types.cjs` — Sistema de tipos

Este módulo define las representaciones de los tipos. Cada tipo es un objeto con dos campos: `baseType` (cadena con el nombre del tipo base) y `dimensions` (array de enteros con las dimensiones si es un array, vacío si es escalar).

Se definen constantes congeladas (`Object.freeze`) para los tipos primitivos, garantizando que no puedan ser mutados accidentalmente a lo largo del análisis:

```js
const INT   = Object.freeze({ baseType: 'int',             dimensions: [] });
const FLOAT = Object.freeze({ baseType: 'float',           dimensions: [] });
const BOOL  = Object.freeze({ baseType: 'bool',            dimensions: [] });
const CHAR  = Object.freeze({ baseType: 'char',            dimensions: [] });
const ERROR_TYPE = Object.freeze({ baseType: 'ERROR_TYPE', dimensions: [] });
const EMPTY = Object.freeze({ baseType: 'empty',           dimensions: [] });
```

La función auxiliar `makeArrayType(baseType, dimensions)` construye tipos array no congelados para los casos en que el resultado varía en tiempo de análisis. Las funciones de predicado implementadas son `isNumeric`, `isScalarNumeric`, `isScalar`, `isComparable` e `isErrorType`. La función `sameType(a, b)` realiza equivalencia estructural estricta: comprueba que tanto el tipo base como cada dimensión sean idénticos, lo que es necesario para validar la igualdad entre arrays.

### `error-builder.cjs` — Construcción centralizada de errores

Se implementa un módulo de construcción de errores compartido por todas las fases del compilador. La función `createError(message, location, type, extraProps)` genera objetos de error con forma uniforme, normalizando la información de localización mediante `normalizeLocation`, que adapta tanto el formato de Babel (`{start, end}`) como el formato de Jison (`first_line`, `last_line`, etc.).

Se añaden helpers de formato: `formatBinaryOpError` para errores de operadores binarios y `formatTypeMismatch` para incompatibilidades de tipo en asignaciones. La clase `ErrorCollector` encapsula la acumulación de errores para una fase determinada, con métodos `addError`, `hasErrors`, `getErrors` y `clear`.

### `type-promotions.cjs` — Reglas de promoción y compatibilidad

Este módulo centraliza las decisiones de compatibilidad de tipos mediante tablas de consulta, separando tres casos de uso distintos:

`promotionTable` define las conversiones implícitas permitidas para asignación. La única ampliación (*widening conversion*) soportada es `int → float`, preservando la información:

```
'int->int': true,  'int->float': true,  'float->float': true,
'bool->bool': true,  'char->char': true
```

`comparablePromotionTable` define los pares de tipos válidos para operadores relacionales (`<`, `>`, `<=`, `>=`), incluyendo combinaciones numéricas (con promoción `int→float`) y la comparación entre cadenas (`char-char`).

`additivePromotionTable` amplía la tabla anterior para cubrir el operador `+` sobrecargado: cuando uno de los operandos es `char`, el otro se coacciona a `char` también (concatenación de cadenas). Por ejemplo, `'int-char'` y `'char-bool'` devuelven tipo `char`.

Las funciones exportadas son `resultType` (tipo resultado para operaciones numéricas), `canAssign` (compatibilidad de asignación, respetando dimensiones de arrays), `promoteComparable` y `promoteAdditive`.

### `type-rules.cjs` — Clasificación de operadores

El objeto `binaryRules` clasifica cada operador binario en una categoría semántica:

- `additive` — operador `+` (suma aritmética o concatenación)
- `numeric` — operadores `-`, `*`, `/` (solo operandos escalares numéricos)
- `comparable` — operadores `<`, `>`, `<=`, `>=` (resultado `bool`)
- `equality` — operadores `==`, `!=` (resultado `bool`, admite arrays con restricciones)
- `boolean` — operadores `&&`, `||` (solo operandos booleanos escalares)

Esta tabla orienta al método `binaryType` de la clase `TypeChecker` sin duplicar lógica.

### `type-check.cjs` — Comprobador de tipos (núcleo)

La clase `TypeChecker` implementa un método por cada tipo de nodo relevante del AST:

**`literalType`** asigna `INT` a los literales enteros y `FLOAT` a los de coma flotante, distinguiéndolos mediante `Number.isInteger`. Los literales booleanos reciben `BOOL` directamente en el visitor, y los literales de cadena (`StringLiteral`) reciben `CHAR` mediante `stringLiteralType`.

**`identifierType`** recupera el tipo del símbolo desde la entrada de la tabla de símbolos (`node._symbolEntry.type`) y lo normaliza con la función auxiliar `normalizeTypeNode`, que transforma la representación interna de tipos del AST de Drago (nodos `{kind: 'array', size, elementType}`) al formato unificado `{baseType, dimensions}`.

**`variableDecl`** normaliza el tipo declarado y lo persiste tanto en el nodo del AST como en la entrada de la tabla de símbolos del ámbito padre, de modo que los identificadores que referencien esa variable puedan recuperar el tipo correcto.

**`assignmentType`** invoca `canAssign(left, right)` para verificar compatibilidad (incluyendo la promoción `int → float` y la coincidencia exacta de dimensiones en arrays). Si la asignación es inválida, reporta error y propaga `ERROR_TYPE`.

**`unaryType`** valida que el operador `!` se aplique a un booleano escalar y que el operador `-` unario se aplique a un escalar numérico. En ambos casos propaga el tipo adecuado o `ERROR_TYPE`.

**`binaryType`** es el método central: consulta `binaryRules` para obtener la categoría del operador y aplica la lógica correspondiente:

- Para `additive`: rechaza arrays y consulta `promoteAdditive`; si ambos son numéricos, el resultado es numérico; si hay un `char`, el resultado es `char`.
- Para `numeric`: exige que ambos operandos sean escalares numéricos mediante `isScalarNumeric`.
- Para `comparable`: exige escalares y consulta `promoteComparable`, rechazando mezclas de tipos incompatibles (por ejemplo, `char` con `int`).
- Para `equality`: distingue el caso escalar (usando `canAssign` en ambas direcciones) del caso array (usando `sameType` estricto, que rechaza arrays con distintas dimensiones o distinto tipo base).
- Para `boolean`: exige que ambos operandos sean `bool` escalares.

**`memberType`** valida el acceso a arrays (`x[i]`): comprueba que el índice sea un `int` escalar y que el objeto sea de tipo array. El tipo resultado es el tipo del array con una dimensión menos (`dimensions.slice(1)`), permitiendo así la indexación multi-dimensional correcta.

**`statementType`** es compartido por `IfStatement`, `WhileStatement` y `DoWhileStatement`. Comprueba que la condición sea de tipo `bool` escalar. Gestiona además el caso especial en que la condición sea una expresión de asignación, emitiendo el error de forma prioritaria (`prepend: true`).

El traversal completo se construye con `@babel/traverse` registrando un handler `exit` por cada tipo de nodo relevante:

```js
traverse(ast, {
  noScope: true,
  NumericLiteral:       { exit(path) { checker.literalType(path); } },
  BooleanLiteral:       { exit(path) { path.node._type = BOOL; } },
  StringLiteral:        { exit(path) { checker.stringLiteralType(path); } },
  Identifier:           { exit(path) { checker.identifierType(path); } },
  VariableDeclaration:  { exit(path) { checker.variableDecl(path); } },
  AssignmentExpression: { exit(path) { checker.assignmentType(path); } },
  UnaryExpression:      { exit(path) { checker.unaryType(path); } },
  BinaryExpression:     { exit(path) { checker.binaryType(path); } },
  LogicalExpression:    { exit(path) { checker.binaryType(path); } },
  MemberExpression:     { exit(path) { checker.memberType(path); } },
  IfStatement:          { exit(path) { checker.statementType(path); } },
  WhileStatement:       { exit(path) { checker.statementType(path); } },
  DoWhileStatement:     { exit(path) { checker.statementType(path); } },
});
```

Se nota que `LogicalExpression` reutiliza `binaryType`, ya que los operadores `&&` y `||` están catalogados en `binaryRules` como `boolean`.

---

## Conclusión

La implementación del sistema de tipos del transpilador `drg2js` ha requerido diseñar y coordinar cuatro módulos interdependientes: definición de tipos, reglas de promoción, reglas de operadores y el comprobador propiamente dicho. El resultado es una fase de análisis semántico que decora el AST con información de tipo en un único recorrido post-order, garantizando que cualquier incompatibilidad de tipos sea detectada y reportada antes de la generación de código JavaScript.

El diseño adoptado separa claramente la igualdad estructural estricta (`sameType`) de la compatibilidad de asignación (`canAssign`), evitando falsos positivos y falsos negativos. El uso de tablas de promoción facilita la extensión futura del sistema de tipos sin modificar la lógica del comprobador. El patrón *visitor* permite que la fase de comprobación sea completamente independiente del resto del compilador, manteniendo la arquitectura modular del proyecto.
