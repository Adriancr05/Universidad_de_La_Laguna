# Simulador de la máquina RAM (extensión)

Amplía el [simulador original](../original) para que los registros puedan guardar **vectores de tamaño dinámico**. Con esa ampliación se programan en código RAM dos algoritmos de ordenación, **inserción** y **burbuja**, y se compara su coste como número de instrucciones ejecutadas.

## Compilación y ejecución

```bash
make
./ram_sim <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>
```

Por ejemplo:

```bash
./ram_sim tests/Insertion.ram tests/input.txt tests/output.txt
./ram_sim tests/BubleSort.ram tests/input.txt tests/output.txt
```

Además de la cinta de salida, el fichero de salida indica el número de instrucciones ejecutadas:

```
[1,4,4,7,70]
Número de instrucciones ejecutadas: 150
```

Todo lo del simulador original sigue funcionando igual. Los programas `test1.ram` a `test7.ram` también funcionan aquí, con una entrada como `1 2 3 4 5 0`.

## Vectores

| Operando | Significado |
|----------|-------------|
| `i[j]`   | Posición `j` del vector guardado en `Ri`. Por ejemplo, `LOAD 1[2]` → `R0 = R1[2]` |
| `i[*j]`  | Posición guardada en el registro `Rj`. Por ejemplo, `LOAD 1[*3]` → `R0 = R1[R3]` |

- Las posiciones empiezan en 0.
- Los vectores crecen al escribir en una posición nueva: `STORE 4[3]` crea `R4 = [0,0,0,R0]`.
- `WRITE i` escribe el vector completo y `WRITE i[j]` un solo elemento.
- En las cintas, los vectores se escriben entre corchetes. `5 [1,4,70,7,4]` son el tamaño `n` y el vector `A`.
- Se detectan los accesos fuera del vector, indexar un registro que no es un vector, cargar un vector entero en el acumulador o guardar un vector dentro de otro.

## Algoritmos de ordenación

[`Insertion.ram`](tests/Insertion.ram) y [`BubleSort.ram`](tests/BubleSort.ram) implementan el pseudocódigo del enunciado. Leen `n` y el vector `A` de la cinta de entrada y escriben el vector ordenado.

Número de instrucciones ejecutadas:

| n  | Inserción (ordenado) | Inserción (inverso) | Burbuja (ordenado) | Burbuja (inverso) |
|----|---------------------:|--------------------:|-------------------:|------------------:|
| 5  | 105 | 239  | 216  | 266  |
| 10 | 225 | 864  | 811  | 1036 |
| 20 | 465 | 3239 | 3126 | 4076 |
| 30 | 705 | 7114 | 6941 | 9116 |

- **Inserción:** crece de forma **lineal** cuando el vector ya está ordenado (el bucle interior no se ejecuta) y **cuadrática** en el peor caso, el vector inverso.
- **Burbuja:** es cuadrática siempre, porque recorre todos los pares aunque el vector ya esté ordenado.

Los dos programas se han comprobado con 400 vectores aleatorios (con negativos y repetidos), comparando el resultado con una ordenación de referencia.

## Estructura

```
.
├── include/
│   ├── data_memory.h     # Registros enteros o vectores, con comprobación de rangos
│   ├── instruction.h     # Instrucciones con operandos i[j] e i[*j]
│   ├── operand.h         # Operando, modo de direccionamiento y posición del vector
│   ├── register.h        # RegisterInt y RegisterVector
│   ├── tape.h            # Cintas con celdas que son números o vectores
│   └── ...               # El resto, igual que en la versión original
├── src/
├── tests/
│   ├── BubleSort.ram     # Ordenación por burbuja
│   ├── Insertion.ram     # Ordenación por inserción
│   ├── input.txt         # 5 [1,4,70,7,4]
│   ├── output.txt
│   └── test1.ram … test7.ram
├── makefile
└── readme.md
```
