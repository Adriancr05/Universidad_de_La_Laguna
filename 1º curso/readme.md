# 1º curso · Grado en Ingeniería Informática

**Universidad de La Laguna · Curso 2023/2024 · 60 ECTS**

El primer curso sienta las bases del grado. Combina la **programación en C++**, las **matemáticas** y la **física**, el funcionamiento del computador desde el **ensamblador** hasta las **puertas lógicas**, y asignaturas de **empresa** y **diseño gráfico**. Cada carpeta tiene su propio README con el temario de la guía docente y una descripción de lo que hice.

## Asignaturas

| 1er cuatrimestre | 2º cuatrimestre |
|------------------|-----------------|
| [Álgebra](Álgebra) | [Algoritmos y Estructuras de Datos](Algoritmos%20y%20Estructuras%20de%20Datos) |
| [Cálculo](Cálculo) | [Expresión Gráfica en Ingeniería](Expresión%20Gráfica) |
| [Fundamentos Físicos para la Ingeniería](Fundamentos%20Físicos%20para%20la%20Ingeniería) | [Optimización](Optimización) |
| [Informática Básica](Informática%20Básica) | [Principios de Computadores](Principios%20de%20Computadores) |
| [Organizaciones Empresariales](Organizaciones%20Empresariales) | [Sistemas Electrónicos Digitales](Sistemas%20Electrónicos%20Digitales) |

Todas las asignaturas son de 6 ECTS.

## ⭐ Proyectos destacados

### 🕸️ Clase GRAFO con algoritmos clásicos · [Optimización](Optimización)

Programa en C++ con menú que carga grafos dirigidos y no dirigidos desde fichero y les aplica **DFS**, **BFS**, **Kruskal** (árbol generador de mínimo coste) y **Bellman-Ford-Moore** (caminos mínimos con detección de ciclos negativos). Se construyó a lo largo de tres prácticas, ampliando en cada una la misma clase.

### 🧩 Resolución de laberintos con *backtracking* · [Algoritmos y Estructuras de Datos](Algoritmos%20y%20Estructuras%20de%20Datos)

Busca la salida de un laberinto explorando recursivamente y deshaciendo el camino en los callejones sin salida. Reúne en un solo programa las estructuras genéricas de la asignatura, todas implementadas desde cero con plantillas de C++: vectores, matrices, listas enlazadas, pilas y colas. En la misma asignatura están también una **calculadora en notación polaca inversa** y una implementación de **polinomios dispersos**.

### ⚙️ Matrices en ensamblador MIPS · [Principios de Computadores](Principios%20de%20Computadores)

Unas 900 líneas de MIPS que traducen a mano un programa en C++ para manipular matrices de `float` guardadas como estructuras en memoria. Cada opción del menú es una **subrutina** que respeta el convenio de llamadas y usa la pila. Incluye la ampliación hecha en el examen presencial: la suma del perímetro de la matriz.

### 🔢 Contador con secuencia arbitraria en VHDL · [Sistemas Electrónicos Digitales](Sistemas%20Electrónicos%20Digitales)

Diseño completo de un circuito secuencial, desde la tabla de excitación y los **mapas de Karnaugh** hasta una descripción **estructural en VHDL** con biestables T y D. Se simuló en **Vivado** y se implementó en una **FPGA**, con la salida en un display de 7 segmentos.

### 🪑 Taburete paramétrico y Pokeball en 3D · [Expresión Gráfica](Expresión%20Gráfica)

Taburete modelado en **Fusion 360** con un ensamblaje controlado por ocho parámetros. A partir de él se hicieron un diseño propio, sus planos normalizados, el embalaje, la animación del montaje y los renderizados. La asignatura terminó con una introducción a **Blender**: el modelado, el renderizado y la animación de una Pokeball.

### 💼 Mentor Mingle · [Organizaciones Empresariales](Organizaciones%20Empresariales)

Plan de empresa completo, hecho en grupo, para una plataforma de clases particulares online para alumnos de ESO y Bachillerato. Incluye el *Business Model Canvas*, el análisis del entorno, la estructura organizativa, los estados financieros con sus ratios, el umbral de rentabilidad y la estrategia de marketing.

## Tecnologías del curso

| Área | Herramientas |
|------|--------------|
| Programación | C++17 · g++ · Make · Linux |
| Bajo nivel | Ensamblador MIPS · QtSpim |
| Hardware | VHDL · Vivado · FPGA |
| Diseño 3D | Autodesk Fusion 360 · Blender |

