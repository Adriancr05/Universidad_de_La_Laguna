# Principios de Computadores

| **Curso**        | 1º · 2º cuatrimestre · 2023/2024     |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Formación básica            |
| **Departamento** | Ingeniería Informática y de Sistemas |

Introducción a cómo funciona un computador por dentro: cómo se representa la información, qué es el juego de instrucciones de un procesador y cómo se organiza una máquina de Von Neumann. La parte práctica consiste en **programar en ensamblador MIPS** con el simulador **QtSpim**, traduciendo a mano programas escritos en C++. La asignatura sigue un modelo de clase invertida (*flipped classroom*) con tutoriales en vídeo previos a cada sesión.

## Temario

**Bloque I: Representación de la información**
- Representación de números naturales, enteros y en coma flotante. Representación de caracteres.

**Bloque II: Arquitectura del juego de instrucciones (MIPS)**
- Tipos, formatos y codificación de instrucciones. Modos de direccionamiento.
- Lenguaje máquina y ensamblador, y su relación con los lenguajes de alto nivel.
- Niveles de descripción de un computador.

**Bloque III: Descripción funcional del computador**
- Modelo de Von Neumann y rendimiento.
- Unidades funcionales: buses, memoria, entrada/salida, ALU y unidad de control.

## Conceptos trabajados en las prácticas

- Registros de propósito general y del coprocesador de coma flotante (simple y doble precisión).
- Llamadas al sistema (`syscall`) para la entrada/salida.
- Traducción de estructuras de control (`if`, `while`, `for`) a saltos condicionales.
- Acceso a memoria, *arrays* y estructuras (`struct`) mediante desplazamientos.
- **Subrutinas**: convenio de paso de parámetros (`$a0-$a3`, `$f12`), valores de retorno y uso de la pila para guardar registros.

Cada fichero `.s` incluye al principio, comentado, el código C++ original y la asignación de variables a registros, de modo que la traducción se puede seguir línea a línea.

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| PR1 | [Número e](1%20-%20Número%20e) | Aproximación del número *e* con su serie de Taylor hasta alcanzar el error máximo que indica el usuario. Usa aritmética en coma flotante de doble precisión e incluye la versión en C++. |
| PR2 | [IMC](2%20-%20IMC) | Cálculo del índice de masa corporal y clasificación en categorías (bajo peso, normal, sobrepeso, obesidad), con bucle de entrada y validación de datos. |
| PR3 | [Matrices con Funciones](3%20-%20Matrices%20con%20Funciones) | Programa con menú para manipular matrices almacenadas como estructuras en memoria, organizado en **subrutinas**. |
| ME1 | [Potencia Vector](4%20-%20Potencia%20Vector) | Microexamen práctico presencial. Funciones anidadas `eleva(x, n)` y `potencia_vect(v, largo, expo)` sobre vectores de `double`: eleva cada elemento a una potencia y devuelve la suma acumulada. |

## Proyecto destacado: Matrices con funciones (PR3)

Es el programa más completo de la asignatura, con unas 900 líneas de MIPS. Trabaja con matrices de `float` definidas como `struct { int nFil; int nCol; float elementos[]; }`. Su menú permite cambiar la matriz de trabajo, modificar el valor de un elemento, intercambiar un elemento con su opuesto o encontrar el mínimo. Cada opción es una subrutina independiente que respeta el convenio de llamadas de MIPS.

- [`matrix.s`](3%20-%20Matrices%20con%20Funciones/src/mips/matrix.s): versión entregada.
- [`matrix_modified.s`](3%20-%20Matrices%20con%20Funciones/src/mips/matrix_modified.s): incluye la **modificación que se pide hacer de forma presencial** para superar la práctica. Añade la opción **(8) Suma del perímetro**, que recorre la primera y la última fila y columna de la matriz.

## Estructura

```
Principios de Computadores/
├── 1 - Número e/
│   ├── docs/guionPR1.pdf
│   └── src/
│       ├── mips/e.s           # Solución en MIPS
│       └── C++/               # e.cc (versión propia) y e_mips.cc (código C++ que se traduce)
├── 2 - IMC/src/mips/imc.s
├── 3 - Matrices con Funciones/
│   ├── docs/Guion_PR3.pdf
│   └── src/mips/              # matrix.s y matrix_modified.s
└── 4 - Potencia Vector/src/mips/potencia_vector.s
```

## Cómo ejecutarlo

Abre los ficheros `.s` con [QtSpim](https://spimsimulator.sourceforge.net/) (o con [MARS](https://dpetersanderson.github.io/)), cárgalos y ejecútalos. La entrada y la salida se hacen por la consola del simulador.

**Tecnologías:** Ensamblador MIPS · QtSpim · C++
