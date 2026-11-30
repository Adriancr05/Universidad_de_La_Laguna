# Práctica 12 - Drago: LLVM IR

**Asignatura:** Procesadores de Lenguajes\
**Universidad:** Universidad de La Laguna\
**Titulación:** Grado en Ingeniería Informática\
**Curso:** 2025/2026\
**Fecha:** 14 de mayo de 2026

---

## Objetivo

El objetivo de esta práctica es extender el transpilador `drg2js` del lenguaje Drago con una fase de generación de código LLVM IR (*Intermediate Representation*). Esta nueva fase sustituye la generación directa a JavaScript y produce en su lugar código intermedio estándar de la infraestructura LLVM, que puede ser compilado a código nativo mediante `llc` o ejecutado con `lli`.

La fase recibe el AST decorado con información de ámbito y tipo (procedente de las prácticas anteriores) y produce un módulo LLVM IR completo con declaraciones de funciones externas, constantes globales, y una función `@main` con las instrucciones generadas para el programa Drago. La implementación sigue el patrón *visitor* sobre el AST mediante `@babel/traverse` y se organiza en seis módulos con responsabilidades claramente separadas.

---

## Desarrollo

### Arquitectura general

La generación de LLVM IR se estructura en seis módulos interdependientes: `context.cjs`, `type-helpers.cjs`, `emit-helpers.cjs`, `string-helpers.cjs`, `node-value.cjs`, `visitor-helpers.cjs` y el módulo principal `main.cjs`. El recorrido del AST se realiza en modo *post-order* (hook `exit`) con algunas excepciones donde también se usa `enter` para inicializar etiquetas de control de flujo antes de que los hijos sean visitados.

El flujo de datos entre nodos se gestiona mediante un `Map<ASTNode, NodeValue>` denominado `nodeValues`, que asocia a cada nodo su valor LLVM generado (registro temporal o literal) junto con su tipo Drago y, en el caso de los arrays, la dirección de memoria del elemento (`address`). Este diseño evita mutar el AST directamente con los valores emitidos y centraliza la comunicación entre visitors.

### `context.cjs` — Contexto de generación

La clase `CodegenContext` encapsula todo el estado mutable de la fase de generación. Los contadores que gestiona son `tempCounter` (para registros temporales `%tmp_a`, `%tmp_b`, ..., `%tmp_aa`, siguiendo un esquema base-26 similar a las columnas de Excel), `allocaCounter` (para los nombres de variables en pila `%.x.0.addr`) y `labelCounter` (para etiquetas de control de flujo `while.cond_0`, `if.then_1`, etc.).

Las instrucciones emitidas se acumulan en `emitedCode` (código de la función `@main`) o en `globals` (declaraciones globales como literales de cadena), según el flag `{ global: true }` pasado a `emit`. El método `nextGlobalName` genera nombres únicos para constantes globales de cadena (`@.str.0`, `@.str.1`, ...).

La innovación respecto al template original es la adición de un `addressMap` (un `Map` de entradas de la tabla de símbolos a direcciones LLVM) junto con los métodos `getAddress` y `setAddress`. Esto permite que la dirección de una variable declarada con `alloca` sea recuperada correctamente por cualquier visitor posterior que necesite leer o escribir esa variable, incluso cuando el símbolo es accedido desde un ámbito diferente al de la declaración.

```js
getAddress(astNode) {
  if (!astNode || !astNode._symbolEntry) return undefined;
  if (this.addressMap.has(astNode._symbolEntry)) {
    return this.addressMap.get(astNode._symbolEntry);
  }
  return astNode._symbolEntry.address;
}

setAddress(address, astNode) {
  if (astNode && astNode._symbolEntry) {
    astNode._symbolEntry.address = address;
    this.addressMap.set(astNode._symbolEntry, address);
  }
}
```

### `type-helpers.cjs` — Conversión de tipos y preamble del módulo

Este módulo centraliza la traducción entre el sistema de tipos de Drago y los tipos LLVM IR. La función `dragonTypeToLLVM` mapea los tipos escalares: `int → i32`, `float → double`, `bool → i1`, `char → i8*`. La función `dragonArrayTypeToLLVM` construye tipos array anidados de forma recursiva desde la dimensión más interna hacia afuera, produciendo por ejemplo `[3 x [4 x i32]]` para un array bidimensional de enteros de dimensiones 3×4.

La función `getFormatStringConst` selecciona la constante de formato adecuada para `printf` según el tipo: `@.str.i32` para enteros, `@.str.double` para flotantes, y `@.str.char` tanto para cadenas como para booleanos (que se convierten a cadena antes de imprimir).

La función `generateModuleStub` produce el preámbulo completo del módulo LLVM IR, incluyendo las declaraciones de funciones externas de la librería C (`printf`, `sprintf`, `strcpy`, `strcat`, `strlen`, `malloc`, `free`, `memcmp`), el intrínseco de LLVM `@llvm.memset.p0i8.i64` para inicializar arrays a cero, y las constantes globales de cadena para formatos de impresión, cadenas booleanas (`@.str.false`, `@.str.true`) y la tabla de punteros `@.bool.names` para la conversión `bool → string`.

La función `coerceValueForStore` gestiona las coerciones implícitas de tipo: `int → float` (usando `sitofp`), `bool → int` (usando `zext`) e `int → bool` (usando `trunc`), emitiendo la instrucción de conversión correspondiente y devolviendo el nuevo valor temporal.

### `emit-helpers.cjs` — Helpers de emisión de instrucciones LLVM

Este módulo agrupa las funciones auxiliares para emitir llamadas a funciones de la librería C que se usan repetidamente a lo largo de la generación de código, evitando duplicar la lógica de construcción de instrucciones:

`emitStrcpy(ctx, dest, src)` emite una llamada a `@strcpy` y devuelve el registro temporal con el puntero resultado. `emitStrcat(ctx, dest, src)` hace lo propio con `@strcat`. `emitMalloc(ctx, size)` emite una llamada a `@malloc` con el tamaño indicado (en bytes), que puede ser un literal entero o un registro LLVM. `emitStrlen(ctx, ptr)` emite `@strlen` y devuelve el tamaño como `i64`. `emitGEPString(ctx, globalName, len)` emite una instrucción `getelementptr inbounds` para obtener un `i8*` apuntando al inicio de una constante global de tipo `[len x i8]`. `emitPrintf(ctx, fmtPtr, value, valueType)` emite la llamada variádica a `@printf`.

El predicado `isCharScalar(type)` comprueba que un tipo Drago sea `char` escalar (sin dimensiones), y se usa en múltiples puntos para distinguir el manejo de cadenas del de tipos numéricos.

### `string-helpers.cjs` — Escapado de literales de cadena

La función `escapeLLVMString` transforma una cadena JavaScript en una representación compatible con las constantes de cadena de LLVM IR, sustituyendo los caracteres especiales por sus secuencias de escape hexadecimal: `\n → \0A`, `\r → \0D`, `\t → \09`, el carácter nulo por `\00`, las comillas dobles por `\22` y las simples por `\27`. Las contrabarras se escapan primero para evitar dobles escapes.

### `node-value.cjs` — Comunicación de valores entre visitors

La clase `NodeValue` formaliza la información que un nodo del AST transmite a su padre durante el recorrido *post-order*. Cada instancia puede contener un valor r (`value`: registro temporal o literal LLVM), una dirección l (`address`: puntero `alloca` o `getelementptr`) o ambos. El flag `isLiteral` distingue los literales inmediatos de los registros temporales. Los campos `startIdx` y `endIdx` registran el rango de instrucciones emitidas correspondientes a ese nodo en el buffer `ctx.emitedCode`, lo que permite que los visitors de control de flujo reconstruyan los bloques básicos correctamente.

Las funciones `setNodeValue` y `getNodeValue` gestionan el acceso al mapa y normalizan automáticamente los objetos planos a instancias de `NodeValue`. Las funciones `assertNodeValueHasValue` y `assertNodeValueHasAddress` lanzan errores descriptivos si se intenta acceder a un campo ausente, facilitando la depuración.

### `visitor-helpers.cjs` — Visitors especializados

Este módulo implementa los visitors más complejos, factorizados fuera de `main.cjs` para mantener la legibilidad.

**Operadores aritméticos** (`arithHandler`): Para cada operador `+`, `-`, `*`, `/` genera la instrucción LLVM adecuada según el tipo resultado: `add/sub/mul/sdiv` para enteros y `fadd/fsub/fmul/fdiv` para flotantes. Si uno de los operandos es `float` y el otro es `int`, se emite previamente una instrucción `sitofp` para la conversión implícita.

**Operadores lógicos** (`logicHandler`): Los operadores `&&` y `||` se mapean directamente a las instrucciones `and i1` y `or i1` de LLVM, operando sobre valores de tipo `i1`.

**Operadores de comparación** (`comparablesHandler`): Genera instrucciones `fcmp` (para flotantes) o `icmp` (para enteros y booleanos) con los predicados adecuados para cada operador relacional. La versión completa incorpora la coerción `int → i1` cuando se comparan valores booleanos con enteros.

**`boolToGlobalString`**: Convierte un valor `i1` en un puntero `i8*` a la cadena `"true"` o `"false"` usando la tabla global `@.bool.names`. Para ello extiende el `i1` a `i64` con `zext`, calcula el puntero al elemento correspondiente de la tabla mediante `getelementptr`, y carga el puntero de cadena con `load`.

```
%x = zext i1 %bool to i64
%ptr = getelementptr inbounds [2 x i8*], [2 x i8*]* @.bool.names, i64 0, i64 %x
%str = load i8*, i8** %ptr
```

**`visitBinaryExpression`**: Delega en la tabla de dispatch `BINARY_OPS`, que selecciona el handler correcto según el operador. Para el operador `+` con operandos `char`, aplica concatenación de cadenas: calcula las longitudes con `strlen`, suma ambas longitudes más uno (para el nulo terminal), reserva memoria con `malloc`, copia el operando izquierdo con `strcpy` y concatena el derecho con `strcat`.

**`visitWhileStatement`** y **`visitDoWhileStatement`**: Ambos visitors reconstruyen el buffer de código emitido para intercalar las etiquetas de bloque básico correctas. En el caso `while`, el orden es: salto incondicional al bloque `cond`, bloque `cond` con el código de la condición y un `br` condicional, bloque `body` con el cuerpo y un salto de retorno al `cond`, y bloque `end`. En el caso `do-while`, el bloque `body` aparece primero, seguido del bloque `cond` y el `br` condicional. En ambos casos se comprueba si la instrucción precedente ya era un salto para no emitir un `br` redundante.

**`visitIfStatement`**: Reconstruye el buffer con el código de la condición seguido de un `br` condicional, el bloque `then`, el salto al `end`, y opcionalmente el bloque `else` antes del `end`. Si no hay rama `else`, el `br` condicional salta directamente al `end` en caso de condición falsa.

**`visitCallExpression`**: Gestiona la impresión por consola (`console.log`). La función auxiliar `resolveCallArg` determina el tipo LLVM y el formato de printf del argumento, convirtiendo booleanos a cadena mediante `boolToGlobalString` si es necesario. Luego obtiene el puntero a la cadena de formato con `emitGEPString` y emite la llamada a `printf` con `emitPrintf`.

**`visitMemberExpression`**: Gestiona el acceso a elementos de arrays (incluyendo acceso multidimensional). Calcula el puntero al elemento mediante `getelementptr inbounds` después de extender el índice a `i64` con `sext`. Si el nodo no es destino de una asignación ni objeto de otro acceso anidado, emite un `load` para obtener el valor. En caso contrario, solo almacena la dirección en el `NodeValue` para que el visitor de asignación pueda emitir el `store` correspondiente.

**`visitAssignmentExpression`**: Distingue la asignación a identificadores simples (carga la dirección desde `ctx.getAddress`) de la asignación a elementos de array (recupera la dirección del `NodeValue` del `MemberExpression`). En ambos casos aplica `coerceValueForStore` para las conversiones implícitas antes de emitir el `store`.

### `main.cjs` — Punto de entrada de la generación

El módulo `main.cjs` define la función `generateIR(ast, options, source, sourceFile)` que orquesta el recorrido completo del AST. Instancia el `CodegenContext`, el mapa `nodeValues` y el objeto de visitors, y lanza el recorrido con `traverse(ast, { noScope: true, ...visitors })`.

Los visitors de `main.cjs` gestionan directamente los nodos simples:

**`StringLiteral`**: Emite una constante global de tipo `[N x i8]` con el contenido escapado de la cadena (incluyendo el terminador nulo), y luego un `getelementptr` para obtener el `i8*` al inicio. El valor resultante es el registro temporal con el puntero.

**`NumericLiteral`**: No emite instrucciones; simplemente registra el valor numérico como literal en el `NodeValue` con el tipo inferido en la fase de tipo.

**`BooleanLiteral`**: Registra `"true"` o `"false"` como literal de tipo `bool` en el `NodeValue`.

**`Identifier`**: Si el identificador no es destino de declaración, asignación o acceso de miembro, emite un `load` desde la dirección almacenada en el `addressMap` del contexto.

**`VariableDeclarator`**: Implementa tres estrategias de inicialización según el tipo de la variable. Para arrays, emite un `alloca` del tipo array completo seguido de un `bitcast` a `i8*` y un `memset` para inicialización a cero. Para cadenas (`char` escalar), emite un `alloca i8*` y almacena un puntero a la cadena vacía global `@.str.empty`. Para escalares, emite un `alloca` del tipo correspondiente e inicializa con el valor proporcionado (si existe) o con el cero apropiado para el tipo (`0`, `0.0` o `false`).

**`UnaryExpression`**: Delega en la tabla `UNARY_OPS` de `visitor-helpers.cjs`. El operador `!` genera un `xor i1` con `true`. El operador `-` unario genera un `sub i32 0, x` para enteros o un `fneg double x` para flotantes.

Los visitors de control de flujo (`WhileStatement`, `DoWhileStatement`, `IfStatement`) inicializan las etiquetas en el hook `enter` (antes de que los hijos sean visitados, para que estén disponibles durante la reconstrucción del buffer en `exit`) y delegan la lógica de reconstrucción a `visitor-helpers.cjs`.

El resultado final se construye concatenando el preámbulo del módulo (generado por `generateModuleStub`), las declaraciones globales acumuladas en `ctx.globals`, y la función `@main` con el código de `ctx.getCode()` más la instrucción `ret i32 0`.

---

## Conclusión

La implementación de la fase de generación de LLVM IR para el transpilador `drg2js` ha requerido diseñar y coordinar seis módulos con responsabilidades bien delimitadas. El resultado es un generador de código que transforma el AST decorado con información de tipo y ámbito en un módulo LLVM IR válido en un único recorrido del árbol.

El diseño basado en la clase `NodeValue` como canal de comunicación entre visitors resulta especialmente adecuado para la generación de código en estilo SSA (*Static Single Assignment*), ya que cada nodo produce un único valor temporal que puede ser consumido por su padre sin necesidad de consultar el AST ni el buffer de código. El patrón de reconstrucción del buffer de código para los nodos de control de flujo, aunque costoso, garantiza que los bloques básicos de LLVM IR queden correctamente ordenados con sus etiquetas y terminadores, cumpliendo el requisito de la representación en forma de grafo de flujo de control (CFG) que exige LLVM.

La separación entre la tabla de tipos (`type-helpers.cjs`), los helpers de emisión (`emit-helpers.cjs`) y los visitors de operadores (`visitor-helpers.cjs`) facilita la extensión futura del generador para soportar nuevas construcciones del lenguaje sin modificar el núcleo de la fase.
