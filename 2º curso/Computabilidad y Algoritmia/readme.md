# Computabilidad y Algoritmia

| **Curso**        | 2º · 1er cuatrimestre · 2024/2025    |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Formación básica            |
| **Departamento** | Ingeniería Informática y de Sistemas |

La asignatura tiene dos partes. La primera trata la **teoría de lenguajes formales y autómatas**: alfabetos, cadenas, expresiones regulares, autómatas finitos, gramáticas independientes del contexto y máquinas de Turing. La segunda es una introducción a la **algoritmia**: análisis de algoritmos y técnicas de diseño (voraces, divide y vencerás, programación dinámica).

Las prácticas alternan dos formatos. En unas se diseñan y simulan modelos en **JFLAP**, a mano. En otras se programa en **C++** un simulador o un transformador de lo visto en clase, con orientación a objetos, diseño modular y la guía de estilo de Google.

## Temario

| Bloque | Contenido |
|--------|-----------|
| I. Computabilidad | Alfabetos, cadenas y lenguajes. **Autómatas finitos** y lenguajes regulares. Lenguajes y **gramáticas independientes del contexto**. **Máquinas de Turing**. |
| II. Algoritmia | Introducción a la algoritmia. **Análisis de algoritmos**. Métodos algorítmicos: **voraces**, **divide y vencerás** y **programación dinámica**. |

## Prácticas

| Nº | Práctica | Tipo | Qué se hace |
|----|----------|------|-------------|
| 1 | [Cadenas y lenguajes](1%20-%20Cadenas%20y%20Lenguajes) | C++ | Clases `Alphabet`, `String` y `Language`. El programa calcula el alfabeto, la longitud, la inversa y los prefijos y sufijos de las cadenas de un fichero. |
| 2 | [Expresiones regulares](2%20-%20Expresiones%20Regulares) | Diseño | Expresiones regulares para lenguajes formales y para patrones reales (correos de la ULL, teléfonos, códigos postales...). |
| 3 | [Expresiones regulares en C++](3%20-%20Expresiones%20Regulares%20en%20C%2B%2B) | C++ | **Analizador de código C++** con `std::regex`: detecta las variables declaradas, los bucles, los comentarios y la función `main`. |
| 4 | [Autómatas finitos](4%20-%20Autómatas%20Finitos) | JFLAP | Diseño de 10 **DFA** y 7 **NFA**. Cada NFA se convierte en un DFA con la **construcción de subconjuntos** (`*sub.jff`) y después se **minimiza** (`*min.jff`). |
| 5 | [Simulador de autómatas](5%20-%20Simulador%20de%20Autómata) | C++ | **Simulador de autómatas finitos** deterministas y no deterministas, incluidas las transiciones ε. |
| 6 | [Gramáticas](6%20-%20Gramáticas) | JFLAP | Diseño, simplificación y validación de gramáticas regulares e independientes del contexto. |
| 7 | [Forma normal de Chomsky](7%20-%20Forma%20Normal%20de%20Chomsky) | C++ | Transforma una gramática independiente del contexto en una equivalente en **forma normal de Chomsky**. |
| 8 | [Máquinas de Turing](8%20-%20Máquinas%20de%20Turing) | JFLAP | Máquinas de Turing de una cinta y **multicinta**, como la que reconoce *aⁿbⁿcⁿ*. |
| 9 | [Algoritmo voraz](9%20-%20Algoritmo%20Voraz) | C++ | **Árbol de expansión mínima euclídeo** de un conjunto de puntos del plano, con exportación a Graphviz. |
| 10 | [Divide y vencerás](10%20-%20Divide%20y%20Vencerás) | C++ | **Envolvente convexa** con el algoritmo **QuickHull**, también exportable a Graphviz. |

Cada carpeta incluye el enunciado y, en las prácticas de diseño, la memoria con las soluciones.

## Proyectos destacados

### 🤖 Simulador de autómatas finitos (Práctica 5)

Lee la definición de un autómata desde un fichero `.fa` y comprueba una a una las cadenas de un segundo fichero. El fichero indica:
- Los símbolos del alfabeto.
- El número de estados.
- El estado inicial.
- Para cada estado, si es de aceptación y sus transiciones.

Como el simulador mantiene en cada paso el **conjunto de estados activos**, sirve igual para un DFA que para un NFA.

```
$ ./p06_automata_simulator input.fa input.txt
& --- Rejected
100 --- Acepted
010101 --- Acepted
0101010 --- Rejected
```

### 📐 Gramáticas en forma normal de Chomsky (Práctica 7)

Lee una gramática G ≡ (Σ, V, S, P) y aplica el algoritmo de transformación:
1. Sustituye los terminales de las partes derechas por nuevos no terminales.
2. Divide las producciones largas en cadenas de producciones binarias.

Antes comprueba que la gramática no tenga producciones vacías (`&`) ni unitarias.

```
$ ./Grammar2CNF input.gra output.gra
S → aXbX        ──►     S → AC     C → XF     F → BX
                        A → a      B → b
```

### 📍 Algoritmos geométricos: EMST y QuickHull (Prácticas 9 y 10)

- **Voraz**: construye el árbol de expansión mínima uniendo en cada paso los dos subárboles más cercanos, al estilo de **Kruskal**, y da el coste total del árbol.
- **Divide y vencerás**: **QuickHull** busca los puntos extremos en *x*, divide el conjunto con la recta que los une y busca de forma recursiva el punto más alejado a cada lado.

Con la opción `-d`, los dos programas generan un fichero `graph.dot` con la posición real de cada punto. Los PDF `graph1` y `graph2` de cada carpeta son esos ficheros renderizados con Graphviz.

## Compilación y ejecución

```bash
cd "5 - Simulador de Autómata"
make
./p06_automata_simulator input.fa input.txt

cd "../9 - Algoritmo Voraz"
make
./greedy -d < input1.txt
neato -Tpdf graph.dot -o graph.pdf   # Visualizar el árbol
```

Los ficheros `.jff` se abren con [JFLAP](https://www.jflap.org/).

**Tecnologías:** C++17 · Make · JFLAP · Graphviz
