# Práctica 9: Generación de Código y Manipulación de Errores

**Asignatura:** Procesadores de Lenguajes  
**Universidad:** Universidad de La Laguna   
**Titulación:** Grado en Ingeniería Informática  
**Curso:** 2025/2026   
**Fecha:** 16 de abril de 2026

---

## Objetivo

El objetivo de esta práctica es extender el transpilador `drg2js` del lenguaje Drago a JavaScript para incorporar **manipulación de errores en tiempo de ejecución** y **soporte de depuración mediante source maps**.

El problema de partida es que, al transpilar código Drago a JavaScript y ejecutarlo, cualquier error en tiempo de ejecución referencia líneas del fichero JavaScript generado, no del código fuente Drago original. Esto dificulta enormemente la depuración, ya que el programador ve mensajes del tipo:

```
TypeError: cannot read property of undefined at error.js:47:12
```

cuando lo que necesita ver es:

```
TypeError: cannot read property of undefined at error.drg:8:4
```

Para resolver esto se añade al transpilador una ruta de generación de código **manual**, alternativa al uso de `@babel/generator`, que recorre el AST con el patrón *Visitor* y produce simultáneamente el código JavaScript y un fichero `.js.map` (source map). Dicho source map establece la correspondencia exacta entre cada posición del JavaScript generado y su línea y columna correspondiente en el fuente Drago, permitiendo así que los errores de ejecución se traduzcan de vuelta al código original.

---

## Desarrollo

### 1. Arquitectura del sistema

El transpilador sigue el esquema: fuente `.drg` → Léxico/Sintáctico → AST compatible con Babel → generación de código. Se añade una segunda rama de generación manual que produce además un fichero `.js.map`:

```
.drg  →  Lexer + Parser  →  AST  →  [Babel generator]   →  .js
                                 →  [Manual generator]  →  .js  +  .js.map
```

### 2. La clase `Emitter` (`codegen.cjs`)

La clase `Emitter` es el núcleo de la generación manual. Su diseño evita contaminar los nodos del AST almacenando el código generado y los mappings en dos `WeakMap` separados:

```js
this.nodeCode = new WeakMap();     // nodo AST → código JS generado
this.nodeMappings = new WeakMap(); // nodo AST → lista de mappings
```

Los métodos implementados fueron:

- **`setCode` / `getCode`**: almacenan y recuperan el fragmento de código JavaScript asociado a un nodo, sin modificar el nodo en ningún momento.
```js
/** Store generated code for a node without modifying it */
setCode(node, code) {
  if (node) this.nodeCode.set(node, code);
}

/** Retrieve generated code for a node */
getCode(node) {
  if (!node) return undefined;
  return this.nodeCode.get(node);
}
```

- **`setMappings` / `getMappings`**: gestionan la lista de correspondencias de posición para cada nodo.
```js
/** Store source mappings for a node */
setMappings(node, mappings) {
  if (node) this.nodeMappings.set(node, mappings);
}

/** Retrieve source mappings for a node */
getMappings(node) {
  if (!node) return undefined;
  return this.nodeMappings.get(node);
}
```

- **`countLines`**: cuenta los saltos de línea en un fragmento de texto recorriéndolo carácter a carácter, lo que permite saber cuántas líneas ocupa cada sentencia en el fichero generado.
```js
/** Count lines in a string */
countLines(text) {
  if (!text) return 0;
  let count = 0;
  for (const ch of text) if (ch === '\n') count++;
  return count;
}
```

- **`createMapping`**: construye un objeto de correspondencia `{ generated: {line, column}, original: {line, column} }` a partir de la información de localización (`loc`) que Babel almacena en cada nodo del AST.
```js
/** Create a source mapping */
createMapping(node, generatedLine) {
  if (!node || !node.loc) return null;
  return {
    generated: { line: generatedLine, column: 0 },
    original: { line: node.loc.start.line, column: node.loc.start.column },
  };
}
```

- **`shiftMappings`**: desplaza una lista de mappings sumando un offset de línea. Es esencial al componer el código de un bloque: cada sentencia dentro del bloque ocupa líneas distintas, por lo que sus mappings deben ajustarse respecto al inicio del bloque contenedor.
```js
/** Shift mappings by line offset */
shiftMappings(mappings, lineOffset) {
  if (!mappings || lineOffset === 0) return mappings || [];
  return mappings.map(m => ({
    ...m,
    generated: {
      line: m.generated.line + lineOffset,
      column: m.generated.column,
    },
  }));
}
```

### 3. Generación manual del AST: el patrón *Visitor* (`codegen.cjs`)

La función `generateJSManually` utiliza `@babel/traverse` para recorrer el AST. Cada tipo de nodo tiene su *visitor*, que en la fase `exit` (cuando ya se han procesado los hijos) compone el código del nodo padre a partir del código ya generado para sus hijos. Los visitors implementados cubren todos los constructos de Drago:

| Tipo de nodo | Código generado |
|---|---|
| `NumericLiteral`, `BooleanLiteral`, `StringLiteral` | Valor literal como cadena |
| `Identifier` | Nombre de variable, eliminando el prefijo `$` que Drago añade internamente |
| `UnaryExpression` | `operador` + código del argumento |
| `BinaryExpression`, `LogicalExpression` | código izq. + ` operador ` + código der. |
| `AssignmentExpression` | código izq. + ` = ` + código der. |
| `MemberExpression` | `objeto[propiedad]` o `objeto.propiedad` |
| `VariableDeclarator` | `id = init` |
| `VariableDeclaration` | `let declaradores;\n` |
| `ExpressionStatement` | `expresión;\n` |
| `IfStatement` | `if (test) consequent [else alternate]` |
| `WhileStatement` | `while (test) body` |
| `DoWhileStatement` | `do body while (test);\n` |
| `BreakStatement` | `break;\n` |
| `CallExpression` | `callee(args)` |
| `BlockStatement` | `{\n sentencias }\n` con ajuste de línea para mappings |
| `Program` | Concatenación de todas las sentencias del programa |

El caso más delicado es `BlockStatement`: al concatenar las sentencias del bloque, se lleva un contador de líneas (`currentLine`) que se incrementa con cada sentencia añadida. Los mappings de cada sentencia se desplazan con `shiftMappings` antes de acumularlos, logrando así que las correspondencias sean exactas en el fichero final.

```js
/** Custom manual code generation using Emitter */
function generateJSManually(ast, source = '', sourceFile = '') {
  const emitter = new Emitter();

  // @babel/traverse expects a File node as root. The Dragon parser returns a bare Program node, so we wrap it.
  const t = require('@babel/types');
  const root = ast.type === 'File' ? ast : t.file(ast, [], []);

  // Traverse the AST and emit code for each node type
  traverse(root, {
    noScope: true,

    NumericLiteral(path) {
      emitter.setCode(path.node, String(path.node.value));
    },

    BooleanLiteral(path) {
      emitter.setCode(path.node, String(path.node.value));
    },

    StringLiteral(path) {
      emitter.setCode(path.node, JSON.stringify(path.node.value));
    },

    Identifier(path) {
      // Strip the leading $ that Dragon adds to variable names
      const name = path.node.name.startsWith('$')
        ? path.node.name.slice(1)
        : path.node.name;
      emitter.setCode(path.node, name);
    },

    UnaryExpression: {
      exit(path) {
        const argCode = emitter.getCode(path.node.argument) || '';
        emitter.setCode(path.node, `${path.node.operator}${argCode}`);
        const mappings = emitter.getMappings(path.node.argument) || [];
        emitter.setMappings(path.node, mappings);
      }
    },

    BinaryExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    LogicalExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    AssignmentExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    ExpressionStatement: {
      exit(path) {
        const exprCode = emitter.getCode(path.node.expression) || '';
        const code = `${exprCode};\n`;
        emitter.setCode(path.node, code);
        const currentLine = 1;
        const mapping = emitter.createMapping(path.node, currentLine);
        const childMappings = emitter.getMappings(path.node.expression) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...childMappings] : childMappings);
      }
    },

    MemberExpression: {
      exit(path) {
        const objCode = emitter.getCode(path.node.object) || '';
        const propCode = emitter.getCode(path.node.property) || '';
        if (path.node.computed) {
          emitter.setCode(path.node, `${objCode}[${propCode}]`);
        } else {
          emitter.setCode(path.node, `${objCode}.${propCode}`);
        }
        const objMappings = emitter.getMappings(path.node.object) || [];
        const propMappings = emitter.getMappings(path.node.property) || [];
        emitter.setMappings(path.node, [...objMappings, ...propMappings]);
      }
    },

    VariableDeclarator: {
      exit(path) {
        const idCode = emitter.getCode(path.node.id) || '';
        const initCode = path.node.init ? (emitter.getCode(path.node.init) || 'undefined') : 'undefined';
        emitter.setCode(path.node, `${idCode} = ${initCode}`);
      }
    },

    VariableDeclaration: {
      exit(path) {
        const declarators = path.node.declarations
          .map(d => emitter.getCode(d) || '')
          .join(', ');
        const code = `let ${declarators};\n`;
        emitter.setCode(path.node, code);
        const mapping = emitter.createMapping(path.node, 1);
        emitter.setMappings(path.node, mapping ? [mapping] : []);
      }
    },

    IfStatement: {
      exit(path) {
        const testCode = emitter.getCode(path.node.test) || '';
        const consequentCode = emitter.getCode(path.node.consequent) || '';
        let code = `if (${testCode}) ${consequentCode}`;
        if (path.node.alternate) {
          const altCode = emitter.getCode(path.node.alternate) || '';
          code += ` else ${altCode}`;
        }
        emitter.setCode(path.node, code);
        const mapping = emitter.createMapping(path.node, 1);
        const childMappings = [
          ...(emitter.getMappings(path.node.consequent) || []),
          ...(path.node.alternate ? (emitter.getMappings(path.node.alternate) || []) : []),
        ];
        emitter.setMappings(path.node, mapping ? [mapping, ...childMappings] : childMappings);
      }
    },

    WhileStatement: {
      exit(path) {
        const testCode = emitter.getCode(path.node.test) || '';
        const bodyCode = emitter.getCode(path.node.body) || '';
        emitter.setCode(path.node, `while (${testCode}) ${bodyCode}`);
        const mapping = emitter.createMapping(path.node, 1);
        const bodyMappings = emitter.getMappings(path.node.body) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...bodyMappings] : bodyMappings);
      }
    },

    DoWhileStatement: {
      exit(path) {
        const bodyCode = emitter.getCode(path.node.body) || '';
        const testCode = emitter.getCode(path.node.test) || '';
        emitter.setCode(path.node, `do ${bodyCode} while (${testCode});\n`);
        const mapping = emitter.createMapping(path.node, 1);
        const bodyMappings = emitter.getMappings(path.node.body) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...bodyMappings] : bodyMappings);
      }
    },

    BreakStatement: {
      exit(path) {
        emitter.setCode(path.node, 'break;\n');
        const mapping = emitter.createMapping(path.node, 1);
        emitter.setMappings(path.node, mapping ? [mapping] : []);
      }
    },

    CallExpression: {
      exit(path) {
        const calleeCode = emitter.getCode(path.node.callee) || '';
        const argsCode = path.node.arguments
          .map(a => emitter.getCode(a) || '')
          .join(', ');
        emitter.setCode(path.node, `${calleeCode}(${argsCode})`);
        const calleeMappings = emitter.getMappings(path.node.callee) || [];
        emitter.setMappings(path.node, calleeMappings);
      }
    },

    // IMPORTANT: Handle empty statements (just a semicolon)
    EmptyStatement(path) {
      emitter.setCode(path.node, ';\n');
    },

    BlockStatement: {
      exit(path) {
        let body = '';
        let currentLine = 2;
        const allMappings = [];

        for (const stmt of path.node.body) {
          const stmtCode = emitter.getCode(stmt) || '';
          // Skip if no code generated (shouldn't happen)
          if (stmtCode === '') continue;
          
          const stmtMappings = emitter.getMappings(stmt) || [];
          const shifted = emitter.shiftMappings(stmtMappings, currentLine - 1);
          allMappings.push(...shifted);
          body += stmtCode;
          currentLine += emitter.countLines(stmtCode);
        }

        const code = `{\n${body}}\n`;
        emitter.setCode(path.node, code);
        emitter.setMappings(path.node, allMappings);
      }
    },

    Program: {
      exit(path) {
        let body = '';
        let currentLine = 1;
        const allMappings = [];

        for (const stmt of path.node.body) {
          const stmtCode = emitter.getCode(stmt) || '';
          if (stmtCode === '') continue;
          
          const stmtMappings = emitter.getMappings(stmt) || [];
          const shifted = emitter.shiftMappings(stmtMappings, currentLine - 1);
          allMappings.push(...shifted);
          body += stmtCode;
          currentLine += emitter.countLines(stmtCode);
        }

        emitter.setCode(path.node, body);
        emitter.setMappings(path.node, allMappings);
      }
    },
  });

  // Extract final code and mappings from the Program node
  const programNode = ast.type === 'File' ? ast.program : ast;
  const code = emitter.getCode(programNode) || '';
  const mappings = emitter.getMappings(programNode) || [];

  return {
    code,
    map: buildSourceMap(code, source, sourceFile, mappings),
  };
}
```

### 4. Construcción del source map (`codegen.cjs`)

La función `buildSourceMap` toma la lista de mappings acumulada en el nodo `Program` y construye el fichero source map usando la biblioteca `@mozilla/source-map` (`SourceMapGenerator`). Para cada mapping válido llama a `map.addMapping(...)` registrando la posición generada y la original. También se llama a `map.setSourceContent` para incrustar el contenido del fuente Drago directamente en el `.map`, de modo que los depuradores puedan mostrar el código original sin acceder al sistema de ficheros.

```js
/**  Build a source map from mappings */
function buildSourceMap(code, source, sourceFile, mappings) {
  if (!sourceFile) return null;

  const map = new SourceMapGenerator({ file: sourceFile + '.js' });
  
  // Add the original source file and its content
  map.setSourceContent(sourceFile, source);
  
  // Add all mappings collected during traversal
  for (const m of mappings) {
    if (
      m &&
      m.generated && m.generated.line != null && m.generated.column != null &&
      m.original && m.original.line != null && m.original.column != null
    ) {
      map.addMapping({
        generated: { line: m.generated.line, column: m.generated.column },
        source: sourceFile,
        original: { line: m.original.line, column: m.original.column },
      });
    }
  }
  
  const sourceMap = map.toJSON();
  return cleanSourceMapNames(sourceMap);
}
```

Adicionalmente, la función `cleanSourceMapNames` elimina el prefijo `$` de los nombres de variables en el array `names` del source map, asegurando que el depurador muestre los nombres tal como los escribió el programador en Drago.

```js
/** Remove $ prefix from Dragon variable names in source maps */
function cleanSourceMapNames(sourceMap) {
  if (!sourceMap || !Array.isArray(sourceMap.names)) return sourceMap;
  return {
    ...sourceMap,
    names: sourceMap.names.map(name =>
      typeof name === 'string' && name.startsWith('$') ? name.slice(1) : name
    ),
  };
}
```

### 5. Consumo del source map en tiempo de ejecución (`sandbox-helpers.cjs`)

Cuando se ejecuta el código generado con la opción `-s` (`--sandbox`), el módulo `vm` de Node.js ejecuta el JavaScript en un contexto aislado. Si ocurre un error, se captura y se procesa en tres pasos:

1. **`extractLocationFromStack`**: analiza el stack trace del error con una expresión regular para extraer la línea y columna en el fichero JavaScript generado. El nombre del fichero utilizado como VM filename es el del fichero de salida `.js`, lo que permite identificar el frame relevante en la traza.

2. **`mapToDragonSource`**: usa `SourceMapConsumer` para hacer la traducción inversa: dada una posición en el JS generado, devuelve la posición correspondiente en el fuente Drago. Para manejar los casos en que no hay un mapping exacto (por diferencias de columna o compresión), se aplica una búsqueda manual de **Greatest Lower Bound (GLB)**: se recorren todos los mappings de la línea afectada y se selecciona el que tiene la mayor columna generada que sea ≤ a la columna del error. Si tampoco hay candidato GLB, se usa el primer mapping de la línea como fallback.

3. **`formatSandboxRuntimeError`**: construye el mensaje de error final en el formato requerido:
   ```
   Error: <message>
   At source <fichero.drg>:<line>:<column>
   At generated code <fichero.js>:<line>:<column>
   ```

### 6. Integración en el punto de entrada (`drg2js.cjs`)

En el fichero `drg2js.cjs` se pasa el source map producido por `generateJavaScript` a las funciones que lo necesitan:

- `runSandboxWithDiagnostics(code, inputFile, { verbose, map: map, outputFile: options.output })` — se añade `map: map` para que el sandbox pueda traducir errores.
- `writeJsOutput(code, options, map)` — se pasa `map` para que la función de salida escriba el fichero `.js.map` junto al `.js`.

---

## Conclusión

La práctica ha permitido comprender en profundidad el ciclo completo de un transpilador moderno: no basta con traducir código de un lenguaje a otro, sino que es necesario mantener la correspondencia entre ambas representaciones para que la experiencia de depuración sea útil.

Los conceptos clave trabajados han sido el **patrón Visitor** aplicado al recorrido de un AST de Babel, el uso de `WeakMap` para asociar información auxiliar a los nodos sin modificarlos, la generación y consumo de **source maps** en formato estándar (versión 3), y la búsqueda de **Greatest Lower Bound** para localizar el mapping más próximo cuando no existe una correspondencia exacta de columna.

El resultado es un transpilador que, ante un error como:

```
TypeError: Cannot read properties of undefined (reading '0')
```

es capaz de informar con precisión al programador:

```
Error: Cannot read properties of undefined (reading '0')
At source examples/runtime-err02-arrayaccess.drg:6:3
At generated code examples/runtime-err02-arrayaccess.drg.js:4:1
```

señalando exactamente la línea del código fuente Drago donde se originó el problema, independientemente de las transformaciones que haya sufrido el código durante la transpilación.
