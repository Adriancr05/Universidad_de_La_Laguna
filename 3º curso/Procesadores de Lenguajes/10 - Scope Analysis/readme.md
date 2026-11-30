# Práctica 10 - Drago: Scope Analysis

**Asignatura:** Procesadores de Lenguajes  
**Universidad:** Universidad de La Laguna  
**Titulación:** Grado en Ingeniería Informática  
**Curso:** 2025/2026  
**Fecha:** 24 de abril de 2026

---

## Objetivo

El objetivo de esta práctica es implementar la fase de **análisis de ámbito** (*scope analysis*) en el transpilador `drg2js`, que traduce código fuente del lenguaje Drago a JavaScript. El análisis de ámbito es una parte central del análisis semántico de un compilador y se encarga de verificar que el programa fuente cumple las reglas de visibilidad y uso de variables del lenguaje.

Concretamente, se deben validar tres aspectos:

1. **Declaración previa de variables**: ninguna variable puede usarse antes de haber sido declarada.
2. **Doble declaración**: no se puede declarar el mismo identificador más de una vez dentro del mismo ámbito.
3. **Flujo de control**: las sentencias `break` solo pueden aparecer en el interior de un bucle `while` o `do...while`.

Además, el análisis debe construir un **AST decorado** con tablas de símbolos anidadas, siguiendo la regla de ámbito estático (*most closely nested block*), de modo que la información quede disponible para las fases posteriores de generación de código.

---

## Desarrollo

### Estructura general

El trabajo se concentra en dos archivos:

- `src/scope-analysis.cjs` — implementación completa del módulo de análisis de ámbito.
- `bin/drg2js.cjs` — punto de entrada del transpilador, donde se integra la nueva fase.

### Clase `SymbolEntry`

Representa una entrada en la tabla de símbolos. Almacena el nombre del identificador (sin el prefijo `$`), su tipo (tipo base y dimensiones de array), la posición en el código fuente donde fue declarado y una referencia al nodo `BlockStatement` que lo contiene.

```js
class SymbolEntry {
  constructor(name, type, sourceLocation, block) {
    this.name = name;
    this.type = type;        // {baseType: 'int'|'float'|'bool'|'char', dimensions: []}
    this.declaredAt = sourceLocation;
    this.block = block;
  }
}
```

### Clase `Scope`

Representa el ámbito de un bloque. Implementa tres métodos clave:

- **`lookup(name)`**: busca un símbolo en el ámbito actual y, si no lo encuentra, asciende recursivamente por la cadena de ámbitos padre. Implementa así la regla de *bloque anidado más cercano*.

```js
lookup(name) {
  if (this.symbols.has(name)) return this.symbols.get(name);
  if (this.parent) return this.parent.lookup(name);
  return null;
}
```

- **`define(name, entry)`**: intenta registrar un símbolo en el ámbito local. Si el nombre ya existe en este mismo ámbito (no en el padre), devuelve `false` para indicar redeclaración.

```js
define(name, entry) {
  if (this.symbols.has(name)) return false;
  this.symbols.set(name, entry);
  return true;
}
```

- **`getLocalSymbols()`**: devuelve los símbolos declarados localmente en este ámbito, sin incluir los de ámbitos superiores.

```js
getLocalSymbols() {
  return Array.from(this.symbols.values());
}
```

### Clase `ScopeAnalysis`

Implementa el recorrido del AST utilizando **`@babel/traverse`** con un objeto visitor. En lugar de implementar un recorrido manual, se delega en el mecanismo de traversal de Babel, registrando handlers de entrada y salida (`enter`/`exit`) para cada tipo de nodo relevante.

La clase mantiene tres propiedades de estado durante el recorrido:

- `currentScope`: el ámbito activo en cada momento.
- `globalScope`: referencia al ámbito raíz, inicializado al visitar el `Program`.
- `loopStack`: pila de nodos de bucle activos, para validar los `break`.

**Método `analyze`**: arranca el recorrido desde el nodo raíz envolviéndolo en un nodo `File` sintético, lo que permite a `@babel/traverse` operar correctamente sobre el AST del programa. Se pasa `noScope: true` para desactivar el análisis de ámbito propio de Babel y tener control total sobre la gestión de ámbitos.

```js
analyze(ast) {
  const self = this;
  traverse({ type: "File", program: ast }, {
    noScope: true,

    Program: {
      enter(path) { self._enterBlock(path.node); },
      exit()      { self._exitBlock(); }
    },

    BlockStatement: {
      enter(path) {
        if (path.parent.type === 'Program') path.node._drgScope = self.currentScope;
        else self._enterBlock(path.node);
      },
      exit(path) {
        if (path.parent.type !== 'Program') self._exitBlock();
      }
    },

    VariableDeclaration: { enter(path) { /* ver abajo */ } },
    Identifier:          { enter(path) { /* ver abajo */ } },
    WhileStatement:      { enter(path) { self._enterLoop(path.node); }, exit() { self._exitLoop(); } },
    DoWhileStatement:    { enter(path) { self._enterLoop(path.node); }, exit() { self._exitLoop(); } },
    BreakStatement:      { enter(path) { /* ver abajo */ } }
  });
}
```

**Gestión de bloques (`_enterBlock` / `_exitBlock`)**: al entrar en un nodo de bloque (`Program` o `BlockStatement` no inmediatamente hijo de `Program`), se crea un nuevo `Scope` hijo del actual y se anota el nodo con `_drgScope`. Al salir, se restaura el ámbito padre.

```js
_enterBlock(node) {
  this.currentScope = new Scope(node, this.currentScope);
  if (!this.globalScope) this.globalScope = this.currentScope;
  node._drgScope = this.currentScope;
}

_exitBlock() {
  this.currentScope = this.currentScope.parent;
}
```

> **Nota sobre `BlockStatement` hijo directo de `Program`**: el cuerpo del programa ya quedó cubierto al abrir el ámbito de `Program`, por lo que el `BlockStatement` inmediatamente anidado solo recibe una anotación `_drgScope` pero no crea un ámbito nuevo, evitando así doblar el nivel de anidamiento.

**Visita de declaraciones (`VariableDeclaration`)**: extrae el nombre del primer declarador eliminando el prefijo `$`, construye la información de tipo con `extractTypeFromNode` y registra una `SymbolEntry` en el ámbito actual. Si `define` devuelve `false`, se genera un error de redeclaración.

```js
VariableDeclaration: {
  enter(path) {
    const id = path.node.declarations[0].id;
    const name = id.name.slice(1);             // elimina el prefijo '$'
    const typeInfo = extractTypeFromNode(path.node.typeNode);
    const type = { baseType: typeInfo.basicType.baseType, dimensions: typeInfo.dimensions };
    const sourceLocation = id.loc.start;
    const ok = self.currentScope.define(
      name,
      new SymbolEntry(name, type, sourceLocation, self.currentScope.block)
    );
    if (!ok) {
      self._addError('RedeclarationError',
        `Variable '${name}' is already declared in this scope`, sourceLocation, name);
    }
  }
}
```

**Visita de identificadores (`Identifier`)**: solo procesa identificadores con prefijo `$` (variables Drago), ignorando los del entorno JavaScript generado. Además omite el nodo `id` de un `VariableDeclarator` para no confundir la declaración con un uso. Busca la variable en la tabla con `lookup` usando el nombre sin `$`; si no la encuentra emite un error de variable no declarada; si la encuentra, anota el nodo con `_drgScope` y `_symbolEntry`.

```js
Identifier: {
  enter(path) {
    let name = path.node.name;
    if (!name.startsWith('$')) return;
    if (path.parent.type === 'VariableDeclarator' && path.key === 'id') return;
    name = name.slice(1);
    const entry = self.currentScope.lookup(name);
    if (!entry) {
      self._addError('ScopeError',
        `Variable '${name}' is not declared`, path.node.loc.start, name);
    } else {
      path.node._drgScope = self.currentScope;
      path.node._symbolEntry = entry;
    }
  }
}
```

**Gestión de bucles (`_enterLoop` / `_exitLoop`)**: al entrar en un `WhileStatement` o `DoWhileStatement`, se apila el nodo en `loopStack` y se desapila al salir. Esto permite saber en cualquier momento si la ejecución se encuentra dentro de un bucle.

```js
_enterLoop(node) { this.loopStack.push(node); }
_exitLoop()      { this.loopStack.pop(); }
```

**Visita de `break` (`BreakStatement`)**: comprueba que `loopStack` no esté vacía. Si lo está, genera un error de control de flujo. En caso contrario anota el nodo con `_loopNode` apuntando al bucle más cercano.

```js
BreakStatement: {
  enter(path) {
    if (self.loopStack.length === 0) {
      self._addError('BreakError',
        'Break statement must be inside a loop', path.node.loc.start);
    } else {
      path.node._loopNode = self.loopStack.at(-1);
    }
  }
}
```

### Integración en `drg2js.cjs`

En el archivo principal del transpilador se añadió la llamada a `scopeAnalyze` tras el parseo del AST. Si se detectan errores de ámbito, se imprimen por `stderr` con el formato requerido y el proceso termina con código de salida 1, evitando llegar a la generación de código.

```js
if (!options.skipScopeAnalysis) {
  ast = scopeAnalyze(ast, options);
  if (ast._scopeErrors && ast._scopeErrors.length > 0) {
    for (const err of ast._scopeErrors) {
      const loc = err.location;
      const where = loc ? `${inputFile}:${loc.line}:${loc.column}` : inputFile;
      console.error(`Scope Error: ${err.message}\n  at ${where}`);
    }
    process.exit(1);
  }
}
```

La opción `--skip-scope-analysis` permite desactivar esta fase para compatibilidad con tests anteriores.

### Validación con los ejemplos del enunciado

| Fichero           | Error detectado                                      |
|-------------------|------------------------------------------------------|
| `scope-err01.drg` | Variable `a` no declarada (línea 1)                  |
| `scope-err02.drg` | Variable `k` no declarada (l.7) y `j` fuera de ámbito (l.9) |
| `scope-err03.drg` | Redeclaración de `i` en el mismo ámbito (l.3)        |
| `scope-err04.drg` | `break` fuera de un bucle (l.2)                      |

El shadowing (re-declaración de `i` en un bloque interno, como en `scope-err02.drg` línea 5) está correctamente permitido, ya que `define` solo comprueba el ámbito local, y `lookup` devuelve la declaración más cercana.

---

## Conclusión

La práctica ha permitido comprender en profundidad la fase de análisis semántico de un compilador, en particular la gestión de ámbitos y tablas de símbolos. El uso de `@babel/traverse` con un objeto visitor simplifica el recorrido del AST al delegar el walk en la librería, reduciendo el código a los handlers de cada nodo relevante.

El diseño modular —con `SymbolEntry`, `Scope` y `ScopeAnalysis` como clases independientes, y los métodos auxiliares `_enterBlock`/`_exitBlock` y `_enterLoop`/`_exitLoop` para encapsular la gestión de la pila de ámbitos y de bucles— facilita tanto la lectura del código como su eventual extensión para soportar nuevas comprobaciones semánticas (comprobación de tipos, uso de variables no inicializadas, etc.). La integración en el pipeline del transpilador es transparente gracias a la opción `--skip-scope-analysis`, que mantiene la compatibilidad con las pruebas de etapas anteriores.
