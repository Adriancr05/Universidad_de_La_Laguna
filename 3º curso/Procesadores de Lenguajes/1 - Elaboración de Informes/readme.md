[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=22530117)

# Práctica 1 - Elaboración de Informes

* **Universidad:** Universidad de La Laguna

* **Facultad:** Escuela Superior de Ingeniería y Tecnología

* **Grado:** Ingeniería Informática

* **Asignatura:** Procesadores de Lenguajes

* **Autor:** Adrián Castro Rodríguez

* **Fecha:** 5 de febrero de 2026

## 1. ¿Qué es un lenguaje de programación?

Un lenguaje de programación es un lenguaje formal que proporciona un conjunto de reglas sintácticas y semánticas que permiten expresar algoritmos y estructuras de datos. Su objetivo principal es servir como medio de comunicación entre el programador y el ordenador para resolver problemas concretos.

> "Un lenguaje de programación es un medio de comunicación entre el programador y el ordenador."

Los lenguajes de programación suelen clasificarse según la forma en que se ejecutan:

### Tipos de lenguajes de programación

1. Lenguajes compilados
2. Lenguajes interpretados
3. Lenguajes híbridos

![Lenguajes de programación](https://beecrowd.com/wp-content/uploads/2024/04/2023-03-09-Quantas-linguagens-de-programacao-existem.jpg)

Ejemplo de una instrucción simple escrita en un lenguaje de programación: `variable = 10`

Para documentar programas y conceptos relacionados con los lenguajes de programación se utilizan lenguajes de marcado como GitHub Flavored Markdown, muy habitual en proyectos de software.

[GitHub Flavored Markdown](https://github.github.com/gfm/)

## 2. ¿Qué es un procesador de lenguaje?

Un procesador de lenguaje es un programa que analiza, traduce o ejecuta programas escritos en un lenguaje de programación. Su función principal es transformar el código fuente en una forma que pueda ser entendida y ejecutada por la máquina, ya sea directa o indirectamente.

Los principales tipos de procesadores de lenguaje son:

### Tipos de procesadores de lenguaje

* **Compilador**: traduce el programa completo a código máquina.
* **Intérprete**: ejecuta el programa instrucción por instrucción.
* **Transpilador**: herramienta de software que traduce código fuente escrito en un lenguaje de programación de alto nivel a otro lenguaje de nivel similar.

  Se usa para convertir código moderno (ej. TypeScript o ES6+) en versiones compatibles con navegadores antiguos, garantizando que el código funcione en diversos entornos

Un procesador de lenguaje suele dividir su funcionamiento en varias fases (análisis léxico, sintáctico, semántico, etc.), lo que puede representarse gráficamente de la siguiente forma:

```mermaid
graph TD;
    Código_Fuente --> Análisis;
    Análisis --> Traducción;
    Traducción --> Ejecución;
```

[Documentación de GitHub sobre Mermaid](https://docs.github.com/en/get-started/writing-on-github/working-with-advanced-formatting/creating-diagrams)

## 3. Diferencia entre compilador e intérprete

La principal diferencia entre un compilador y un intérprete está en el momento y la forma en que se ejecuta el programa.

* Un compilador traduce todo el programa fuente a código máquina (u otro lenguaje intermedio) antes de ejecutarlo.
* Un intérprete analiza y ejecuta el programa instrucción por instrucción, sin generar un ejecutable independiente.

Estas diferencias pueden resumirse en la siguiente tabla:

| Característica     | Compilador          | Intérprete                |
| ------------------ | ------------------- | ------------------------- |
| Traducción         | Programa completo   | Instrucción a instrucción |
| Ejecución          | Después de compilar | Durante el análisis       |
| Archivo ejecutable | Sí                  | No                        |

Un ejemplo típico de código que se procesa mediante un compilador es el siguiente programa en C:

```c
#include <stdio.h>

int main(int argc, char *argv[]) {

  if (argc < 2) {
    printf("Uso: %s <nombre>\n", argv[0]);
    return 1;
  }

  printf("Hola Mundo %s\n", argv[1]);

  return 0;
}
```

## 4. ¿Qué es un compilador híbrido?

Un compilador híbrido combina características de los compiladores y los intérpretes. En este enfoque, el código fuente se traduce primero a un lenguaje intermedio, que posteriormente es ejecutado por una máquina virtual.

Un ejemplo claro de este modelo es Java, donde el código se compila a bytecode y luego se ejecuta mediante una máquina virtual, pudiendo aplicar técnicas como Just-In-Time compilation (JIT).

Este proceso puede representarse de forma matemática simplificada como una transformación entre lenguajes:

Fórmula: $\sqrt{3x - 1 + (1 + x)^2}$

(la fórmula representa simbólicamente la transformación del código fuente durante el proceso de compilación y ejecución).

Los compiladores híbridos ofrecen un equilibrio entre portabilidad y eficiencia.

## 5. ¿Qué hace un transpilador?

Un transpilador, también conocido como source-to-source compiler, traduce código escrito en un lenguaje de programación a otro lenguaje de nivel similar, manteniendo la lógica del programa original.

Ejemplos habituales de transpilación son:

* TypeScript → JavaScript
* C++ → C

Este tipo de procesadores es muy utilizado en el desarrollo web moderno y en proyectos multiplataforma, donde el código fuente se adapta automáticamente a distintos entornos.

Las herramientas de transpilación y los proyectos de software suelen alojarse en plataformas de control de versiones como GitHub.

[![Transpiladores](https://ingenieriadesoftware.es/wp-content/uploads/2017/10/transpilacion.png)](https://es.javascript.info/polyfills)
