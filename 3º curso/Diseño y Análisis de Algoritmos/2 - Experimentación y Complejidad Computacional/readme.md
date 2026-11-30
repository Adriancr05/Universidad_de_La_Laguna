# Práctica 2 - Experimentación y Complejidad Computacional

* **Universidad:** Universidad de La Laguna
* **Facultad:** Escuela Superior de Ingeniería y Tecnología
* **Grado:** Ingeniería Informática
* **Asignatura:** Diseño y Análisis de Algoritmos
* **Autores:** Adrián Castro Rodríguez y Román Gómez Delgado
* **Fecha:** 24 de febrero de 2026

Simulador de una **máquina RAM** (*Random Access Machine*), el modelo teórico con el que se mide la complejidad de los algoritmos en la asignatura: no tiene concurrencia, todas sus instrucciones tardan un tiempo constante y su coste es el **número de instrucciones ejecutadas**. Está programado en C++ siguiendo los principios **SOLID** y el **patrón estrategia**: cada instrucción es una clase que sabe ejecutarse sobre la máquina.

📄 [Enunciado](docs/Simulador%20de%20la%20m%C3%A1quina%20RAM.pdf)

## La máquina

| Componente | Función |
|------------|---------|
| Memoria de programa | Instrucciones del programa RAM (no modificable). |
| Memoria de datos | Registros `R0`–`R31`; `R0` es el acumulador. |
| Unidad aritmética, lógica y de control | `ADD`, `SUB`, `MUL`, `DIV` y los saltos. |
| Unidad de entrada | Cinta de lectura con cabezal (`READ`). |
| Unidad de salida | Cinta de escritura con cabezal (`WRITE`). |

Instrucciones: `LOAD`, `STORE`, `ADD`, `SUB`, `MUL`, `DIV`, `READ`, `WRITE`, `JUMP`, `JZERO`, `JGTZ` y `HALT`. Operandos: constante (`=i`), directo (`i`) e indirecto (`*i`).

## Versiones

| Carpeta | Contenido |
|---------|-----------|
| [`original/`](original) | El simulador pedido en el enunciado (nota máxima: APTO). |
| [`extension/`](extension) | Registros que guardan **vectores de tamaño dinámico** y dos algoritmos de ordenación escritos en código RAM, inserción y burbuja, cuyo número de instrucciones se compara (APTO+). |

Cada carpeta tiene su propio readme con la compilación, el formato de los ficheros y los resultados.

## Uso

```bash
cd original        # o extension
make
./ram_sim <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>
```

El programa, la cinta de entrada y la cinta de salida son tres ficheros independientes. Si se produce un error, se muestra la línea y la instrucción que lo provocan, y la cinta de salida se vuelca igualmente en el fichero.

## Estructura

```
.
├── docs/                 # Enunciado de la práctica
├── original/             # Simulador de la máquina RAM
└── extension/            # Registros con vectores y algoritmos de ordenación
```

**Tecnologías:** C++17 · Make
