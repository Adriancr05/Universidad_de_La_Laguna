# Optimización

| **Curso**        | 1º · 2º cuatrimestre · 2023/2024                   |
| ---------------- | -------------------------------------------------- |
| **Créditos**     | 6 ECTS · Formación básica                          |
| **Departamento** | Matemáticas, Estadística e Investigación Operativa |

Asignatura de investigación operativa. Enseña a formalizar problemas reales como modelos matemáticos y a resolverlos con técnicas computacionales, en tres bloques: **combinatoria**, **programación lineal** y **optimización en grafos y redes**. En el laboratorio se usan WolframAlpha (problemas de recuento), Google OR-Tools (programación lineal) y **C++** (algoritmos sobre grafos). Esta última parte es el proyecto que recoge esta carpeta.

## Temario

| Bloque | Temas |
|--------|-------|
| Recuento | Principios de combinatoria, permutaciones, variaciones y combinaciones, coeficientes binomiales y principio de inclusión-exclusión. |
| Programación lineal | Formalización de modelos y resolución gráfica. **Método Símplex**, dualidad y Símplex dual. Análisis de sensibilidad. |
| Optimización en grafos | Grafos y redes, coloración, recorridos y conectividad. **Árboles generadores de mínimo coste**, **caminos mínimos** y flujos en redes. |

## Proyecto: la clase GRAFO

📁 [`Grafos/`](Grafos)

Corresponde a las tres prácticas de laboratorio del bloque de grafos, que amplían en cada entrega una misma clase `GRAFO`:

1. **Clase grafo:** carga desde fichero, listas y matriz de adyacencia, y recorridos en profundidad y amplitud.
2. **Algoritmo de Kruskal:** árbol generador de mínimo coste.
3. **Caminos mínimos:** algoritmo de Bellman-Ford-Moore.

El resultado es un programa de consola con menú interactivo que carga un grafo desde un fichero y le aplica distintos algoritmos. El menú cambia según el grafo sea **dirigido** o **no dirigido**.

### Funcionalidades

| Opción | Algoritmo o acción | Tipo de grafo |
|--------|--------------------|---------------|
| `c` | Cargar un grafo desde fichero | Ambos |
| `i` | Información básica (nodos, arcos y tipo) | Ambos |
| `a` / `s` / `p` | Lista de adyacencia / de sucesores / de predecesores | No dirigido / dirigido |
| `y` | Matriz de adyacencia y costes | Ambos |
| `r` | Recorrido en profundidad (DFS) con **preorden y postorden** | Ambos |
| `m` | Recorrido en amplitud (BFS) con predecesores y distancias | Ambos |
| `k` | **Árbol generador de mínimo coste: Kruskal** | No dirigido |
| `b` | **Caminos mínimos: Bellman-Ford-Moore**, con detección de ciclos negativos | Dirigido |

### Detalles de implementación

- El grafo se guarda con **listas de adyacencia** de sucesores (`LS`) y, si es dirigido, también de predecesores (`LP`), además de la matriz de adyacencia (`A`).
- El DFS es recursivo y numera los nodos en preorden y postorden. El BFS usa una cola y calcula a cuántas aristas está cada nodo del origen.
- Bellman-Ford-Moore admite costes negativos y avisa si hay ciclos negativos, porque en ese caso no existen caminos mínimos.

### Formato de los ficheros de grafo

```
n m d        ← nº de nodos, nº de arcos y 1 si es dirigido / 0 si no lo es
i j c        ← un arco del nodo i al nodo j con coste c (m líneas)
```

Ejemplo (`tests/PDM1.gr`):

```
5 6 1
1 2 3
1 3 5
2 3 -2
2 4 1
...
```

### Compilación y ejecución

```bash
cd Grafos
g++ -std=c++17 -Iinclude src/*.cpp -o grafo
./grafo tests/PDM1.gr
```

### Estructura

```
Grafos/
├── include/grafo.h   # Declaración de la clase GRAFO
├── src/grafo.cpp     # Implementación de los algoritmos
├── src/main.cpp      # Menú interactivo
├── tests/            # Grafos de prueba
└── docs/             # Guiones de las prácticas (clase grafo, Kruskal, caminos mínimos)
```

**Tecnologías:** C++17
