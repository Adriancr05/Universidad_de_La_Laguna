# Informática Básica

| **Curso**        | 1º · 1er cuatrimestre · 2023/2024    |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Formación básica            |
| **Departamento** | Ingeniería Informática y de Sistemas |

Primera asignatura de programación del grado. Además de enseñar a programar en **C++** desde cero, introduce las herramientas básicas de trabajo de un ingeniero informático: el sistema operativo **Linux** a nivel de usuario, la compilación desde terminal con `Makefile`, un entorno de desarrollo (IDE) y el control de versiones. La asignatura se organiza en una práctica de laboratorio semanal, que se corrige y evalúa en clase, y exige que los identificadores y la documentación del código estén en inglés.

## Temario

1. **Fundamentos de sistemas operativos: Linux.**
2. **Fundamentos de programación en C++.**
   - Lenguajes, compiladores e intérpretes. Algoritmo, programa, variable, expresión y tipos de datos.
   - Programación estructurada y modular: estructuras de control, funciones, paso de parámetros, ámbitos, recursividad y E/S.
   - Tipos de datos estructurados: vectores.
   - Introducción a la programación orientada a objetos: clases y objetos.
   - Documentación, prueba y depuración de programas.
3. **Conceptos básicos de redes.**
4. **Conceptos básicos de bases de datos.**

## Contenido de la carpeta

| Nº  | Bloque                                                                       | Qué se hace                                                                                                                                                                                                                                                           |
| --- | ---------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | [Primeros Programas en C++](1%20-%20Primeros%20Programas%20en%20C++)         | 19 programas cortos con variables, condicionales y bucles: Fibonacci, divisores, potencias de dos, inversión de dígitos…                                                                                                                                              |
| 2   | [Funciones, Strings y Ficheros](2%20-%20Funciones,%20Strings%20y%20Ficheros) | Programas **modulares** divididos en `main`, cabecera e implementación, cada uno con su `Makefile`: coeficiente binomial, aproximación del seno y el coseno con series de Taylor, triángulos rectángulos de lados enteros, búsqueda de subcadenas, conteo de vocales… |
| 3   | [Exercism](3%20-%20Exercism)                                                 | Ejercicios de [Exercism](https://exercism.org/tracks/cpp) validados con tests automáticos: `robot-simulator`, `complex-numbers`, `pacman-rules`, `lasagna`…                                                                                                           |
| 4   | [Jutge](4%20-%20Jutge)                                                       | 57 problemas resueltos en el juez online [Jutge.org](https://jutge.org/), organizados por temas (alternativas, iteraciones, secuencias, funciones, arrays…).                                                                                                          |
| 5   | [Clases](5%20-%20Clases)                                                     | Introducción a la programación orientada a objetos: clases propias con sobrecarga de operadores.                                                                                                                                                                      |

## Proyectos destacados

### 🧱 Clases (bloque 5)

Son las prácticas más completas de la asignatura. Cada una tiene su clase, su programa de prueba y su `Makefile`:

- **`rational`**: números racionales con simplificación por máximo común divisor y operadores aritméticos y de E/S (`>>`, `<<`) sobrecargados. Lee las operaciones de un fichero de entrada y escribe los resultados en otro.
- **`complex`**: números complejos y sus operaciones.
- **`date`**: fechas con validación, incluidos los años bisiestos.
- **`computeint`**: utilidades sobre enteros como el factorial, la primalidad, los primos perfectos o los números coprimos.
- **`point2D`** y **`circle`**: composición de clases. Un círculo se define con un `Point2D` como centro y un radio.

### ✂️ Funciones, Strings y Ficheros (bloque 2)

Primer contacto con la compilación separada y `make`. Destaca `sin_cos`, que aproxima el seno y el coseno de un ángulo con su desarrollo en serie de Taylor.

### 🏆 Jutge y Exercism (bloques 3 y 4)

Resolución de problemas con corrección automática como complemento a las prácticas semanales.

## Compilación

Los bloques 2 y 5 incluyen `Makefile`:

```bash
cd "5 - Clases/rational"
make
./rational input.txt output.txt
```

El resto son programas de un solo fichero:

```bash
g++ -std=c++17 01.cc -o 01
```

**Tecnologías:** C++17 · Make · Linux
