# Estructura de Computadores

| **Curso**        | 2º · 1er cuatrimestre · 2024/2025    |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria                 |
| **Departamento** | Ingeniería Informática y de Sistemas |

Asignatura sobre la **estructura y la arquitectura** de un computador: la CPU, la jerarquía de memoria y la unidad de control. Es la continuación de [Principios de Computadores](../../1º%20curso/Principios%20de%20Computadores) y [Sistemas Electrónicos Digitales](../../1º%20curso/Sistemas%20Electrónicos%20Digitales) de primero. En las prácticas, las unidades funcionales se modelan con el lenguaje de descripción de hardware **Verilog** y se simulan con **Icarus Verilog** y **GTKWave**.

## Temario

| Módulo | Contenido |
|--------|-----------|
| I. Visión general | Niveles de abstracción. El computador de **Von Neumann**: CPU, memoria, E/S y microarquitectura. **Arquitectura del repertorio de instrucciones**. Dimensiones de diseño: tipos, coste, rendimiento y paralelismo. El bus. |
| II. Memoria | Organización física de la memoria e interfaz con la CPU y la E/S. **Memoria caché**. **Memoria virtual**. |
| III. Aritmética | Estructura y operaciones de la **ALU** de enteros. Aritmética en **punto flotante**. |
| IV. Unidad de control | Organización y métodos de diseño de la **unidad de control**. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [ALU](1%20-%20Alu) | Diseño incremental de una **ALU combinacional de 4 bits** con 8 operaciones y *flags* de cero, acarreo y signo. |
| 2 | [Procesador](2%20-%20Procesador) | **Camino de datos de una CPU simple** de un solo ciclo y simulación de las señales de su **unidad de control**, ciclo a ciclo, para ejecutar un programa en memoria. Tiene dos partes: la [actividad previa](2%20-%20Procesador/Previa) y la [modificación hecha en clase](2%20-%20Procesador/Modificación%20%28Clase%29), que añade **saltos relativos** al procesador. |

## Proyectos destacados

### ➕ ALU de 4 bits (Práctica 1)

La ALU se construye de abajo arriba. Cada módulo está en su propio fichero y tiene su propio *testbench*:

- [`src/modules/`](1%20-%20Alu/src/modules): **semisumadores** y **sumadores completos** escritos de varias formas (con puertas, con operadores y con descripción de comportamiento) y un sumador de 4 bits.
- [`src/alu/`](1%20-%20Alu/src/alu): los bloques de la ALU.
  - Multiplexores 2:1 y 4:1.
  - Celda lógica y unidad lógica de 4 bits.
  - Sumador de 4 bits en dos versiones: con sumadores completos (`sum4.v`) y con asignación continua (`sum4_ca.v`).
  - Complementador a uno.
  - **Módulo de preprocesamiento**, que modifica los operandos para que un mismo sumador pueda calcular operaciones distintas.

| `Op` | Operación | `Op` | Operación |
|------|-----------|------|-----------|
| `000` | A | `100` | A AND B |
| `001` | −A | `101` | A OR B |
| `010` | A + B | `110` | A XOR B |
| `011` | A + 1 | `111` | NOT A |

Las ecuaciones de las señales de control del preprocesador (`add1`, `op1_A`, `op2_B`, `cpl`) se obtuvieron con mapas de Karnaugh, recogidos en [`docs/Preprocess.pdf`](1%20-%20Alu/docs/Preprocess.pdf). Con las líneas `c_in` y `carry`, la ALU se puede encadenar por ***bit slicing*** para obtener una ALU más ancha.

### 🧠 CPU de un solo ciclo (Práctica 2)

En la [actividad previa](2%20-%20Procesador/Previa/Actividad%20Previa%202.pdf), [`microc.v`](2%20-%20Procesador/Previa/microc.v) es el camino de datos de un procesador con **arquitectura Harvard**, con memoria de programa y banco de registros separados:

- Instrucciones de 16 bits y un **PC de 10 bits**, que direcciona hasta 1024 instrucciones.
- **Banco de 16 registros de 8 bits**, que hace también de memoria de datos.
- Multiplexores que eligen entre el siguiente PC y la dirección de salto, y entre el resultado de la ALU y un inmediato.
- ALU de 8 operaciones con *flag* de cero, que se usa para los saltos condicionales.

En el *testbench* ([`microc_tb.v`](2%20-%20Procesador/Previa/microc_tb.v)) se fijan a mano, ciclo a ciclo, las señales que generaría la unidad de control (`s_inc`, `s_inm`, `we3`, `wez`, `Op`) para ejecutar el programa de [`progfile.dat`](2%20-%20Procesador/Previa/progfile.dat), que multiplica por sumas sucesivas:

```asm
        jmp Start
Start:  li  0, R2       ; destino del cálculo
        li  2, R1       ; número de iteraciones
        li  4, R3       ; valor a sumar
        li  1, R4       ; decremento
Iter:   add R2, R3, R2
        sub R1, R4, R1
        jnz Iter
Fin:    jmp Fin
```

#### Modificación en clase: saltos relativos

En la [modificación](2%20-%20Procesador/Modificación%20%28Clase%29) se amplía el camino de datos para que admita **saltos relativos al PC**, además de los absolutos:
- El sumador del PC ya no suma siempre 1. Un multiplexor controlado por `s_inc` elige entre sumar 1 y sumar el desplazamiento de la instrucción.
- Una nueva señal de control, **`s_abs`**, elige entre esa suma y la dirección de salto absoluta.

Con ella se añaden las instrucciones `jr` (salto relativo) y `jrz` (salto relativo si el *flag* de cero está activo). El nuevo programa usa un bucle con saltos relativos, y el *testbench* vuelca también el contenido de los registros para comprobar el resultado en GTKWave:

![Simulación en GTKWave](2%20-%20Procesador/Modificación%20%28Clase%29/Captura%20GtkWave.png)

```asm
        jmp Start
Start:  li  5, R7
        li  3, R5
        and R7, R5, R9  ; R7 & R5 -> R9
Bucle:  sub R5, R9, R5  ; R5 - R9 -> R5
        jrz Fin         ; salto relativo a Fin si es cero
        add R7, R9, R7  ; R7 + R9 -> R7
        jr  Bucle       ; salto relativo a Bucle
Fin:    jr  Fin
```

## Simulación

Requiere [Icarus Verilog](https://steveicarus.github.io/iverilog/) y [GTKWave](https://gtkwave.sourceforge.net/).

```bash
# Práctica 1: ALU
cd "1 - Alu/src/alu"
iverilog -o alu alu_tb.v alu.v preprocess.v ul4.v cl.v sum4.v fa.v compl1.v mux2_1.v mux4_1.v
vvp alu

# Práctica 2: procesador (igual en "Modificación (Clase)")
cd "2 - Procesador/Previa"
iverilog -o microc_tb microc_tb.v microc.v componentes.v memprog.v alu.v
vvp microc_tb
gtkwave microc_tb.vcd
```

**Tecnologías:** Verilog · Icarus Verilog · GTKWave
