# Simulador de la máquina RAM (original)

Simulador de la máquina RAM descrito en el [enunciado](../docs/Simulador%20de%20la%20m%C3%A1quina%20RAM.pdf).

## Compilación y ejecución

```bash
make
./ram_sim <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>
```

Por ejemplo:

```bash
./ram_sim tests/test7.ram tests/input.txt tests/output.txt
```

## Formato de los ficheros

**Programa RAM.** Una instrucción por línea, con una etiqueta opcional delante (`bucle: LOAD 1`). Las instrucciones pueden ir en mayúsculas o minúsculas y todo lo que sigue a `#` es un comentario.

| Instrucción | Efecto |
|-------------|--------|
| `LOAD op` | `R0 = op` |
| `STORE op` | Guarda `R0` en el registro indicado (no admite `=i`). |
| `ADD op`, `SUB op`, `MUL op`, `DIV op` | `R0 = R0 ± op`, `R0 * op`, `R0 / op` |
| `READ op` | Lee de la cinta de entrada y lo guarda en el registro indicado. |
| `WRITE op` | Escribe el operando en la cinta de salida. |
| `JUMP etiq` | Salto incondicional. |
| `JZERO etiq`, `JGTZ etiq` | Salto si `R0 == 0` o si `R0 > 0`. |
| `HALT` | Fin del programa (también termina al acabarse las instrucciones). |

| Operando | Significado |
|----------|-------------|
| `=i` | La constante `i`. |
| `i` | El registro `Ri`. |
| `*i` | El registro cuyo número está guardado en `Ri`. |

`READ 0` y `WRITE 0` no son válidas, porque no se puede leer ni escribir el acumulador.

**Cintas.** Números enteros separados por espacios o saltos de línea.

## Errores detectados

Se indica siempre la línea y la instrucción:

```
Línea 7 (STORE =2). Error: Direccionamiento inmediato no permitido en STORE
```

Instrucción desconocida, operando que falta o no es válido, etiqueta inexistente, `STORE =i`, `READ =i`, `READ 0`, `WRITE 0`, división por cero, registro inexistente y fin de la cinta de entrada. Aunque haya un error, la cinta de salida se vuelca en el fichero.

## Programas de prueba

Con la entrada de [`tests/input.txt`](tests/input.txt) (`1 2 3 4 5 0`):

| Programa | Qué hace | Salida |
|----------|----------|--------|
| [`test1.ram`](tests/test1.ram) | Copia la entrada hasta encontrar un 0. | `1 2 3 4 5` |
| [`test2.ram`](tests/test2.ram) | Reconoce las palabras con el mismo número de 1 y de 2. | `0` |
| [`test3.ram`](tests/test3.ram) | Contiene `STORE =2`: debe fallar. | Error en la línea 7 |
| [`test4.ram`](tests/test4.ram) | Escribe el doble de cada valor. | `2 4 6 8 10` |
| [`test5.ram`](tests/test5.ram) | Escribe la suma de los valores. | `15` |
| [`test6.ram`](tests/test6.ram) | Contiene `WRITE 0`: debe fallar. | Error en la línea 8 |
| [`test7.ram`](tests/test7.ram) | Guarda los valores desde `R3` y escribe su triple. | `3 6 9 12 15` |

## Estructura

```
.
├── include/
│   ├── control_unit.h    # Unidad aritmética, lógica y de control
│   ├── data_memory.h     # Registros R0-R31
│   ├── instruction.h     # Jerarquía de instrucciones (una clase por instrucción)
│   ├── memory.h          # Memoria de programa
│   ├── operand.h         # Operando y modo de direccionamiento
│   ├── parser.h          # Lectura del programa RAM y tabla de etiquetas
│   ├── ram.h             # La máquina: ejecuta el programa
│   ├── register.h
│   ├── tape.h            # Cintas de entrada y salida
│   └── tools.h           # Argumentos y ejecución
├── src/                  # Implementación de cada clase y main.cc
├── tests/                # Programas RAM de prueba y cintas
├── makefile
└── readme.md
```
