# Sistemas Electrónicos Digitales

| **Curso**        | 1º · 2º cuatrimestre · 2023/2024               |
| ---------------- | ---------------------------------------------- |
| **Créditos**     | 6 ECTS · Formación básica                      |
| **Departamento** | Ingeniería Industrial (Tecnología Electrónica) |

Fundamentos de la electrónica digital y del flujo de diseño de sistemas digitales sobre **lógica programable (FPGA)**. Los circuitos se describen en **VHDL**, se simulan e implementan con **Vivado** (AMD/Xilinx) y se prueban en una placa de desarrollo. Las prácticas se evalúan con dos microexámenes y dos **entregables**, que son informes técnicos de diseño. Esta carpeta recoge esos dos entregables.

## Temario

| Módulo | Contenido |
|--------|-----------|
| I. Fundamentos | Álgebra de Boole, puertas lógicas y módulos SSI, familias lógicas y arquitecturas de lógica programable. |
| II. Sistemas combinacionales | Funciones booleanas, formas canónicas, términos redundantes, **minimización (Karnaugh)**, VHDL, implementación con LUTs y módulos MSI. |
| III. Sistemas secuenciales | **Biestables**, VHDL secuencial, sistemas secuenciales autónomos (contadores) y máquinas de **Moore y Mealy**. |
| IV. FPGA y flujo de diseño | PLDs, arquitectura de una FPGA y flujo de diseño con FPGA. |
| V. Circuitos aritméticos | Semisumadores, sumadores y restadores. |

## Entregables

| Nº | Tarea | Qué se hace |
|----|-------|-------------|
| E1 | [Funciones](1%20-%20Funciones) | Simulación de dos funciones lógicas de 4 variables. A partir del número hexadecimal que define la tabla de verdad, se obtiene la tabla, se simplifica la función con mapas de Karnaugh y se describe en VHDL. |
| E2 | [Flip Flops](2%20-%20Flip%20Flops) | Diseño e implementación de un **contador con secuencia arbitraria** hecho con biestables. La cuenta se muestra en LEDs y en un display de 7 segmentos. |

Cada carpeta contiene el enunciado y el informe entregado en `docs/` y el código VHDL en `src/`.

## Proyecto destacado: contador aleatorio (E2)

Cada alumno recibió una secuencia distinta, un tipo de biestable para cada bit y la indicación de si el contador debía ser cíclico. Mi asignación fue:

| Secuencia | Biestables (A B C D) | Cíclico |
|-----------|----------------------|---------|
| 6 → 2 → 9 → 7 → 3 → 0 → 1 → 5 → 4 → 8 | T, T, T, D | Sí |

Proceso de diseño, detallado en el [informe](2%20-%20Flip%20Flops/docs/Informe.pdf):

1. Tabla de transiciones y de excitación de los biestables.
2. Simplificación de las entradas `TA`, `TB`, `TC` y `DD` con mapas de Karnaugh, usando los estados 10 a 15 como indiferencias.
3. Descripción **estructural** en VHDL a partir de los biestables.
4. Simulación del cronograma en Vivado e implementación en la FPGA.

Ficheros VHDL:

| Fichero | Descripción |
|---------|-------------|
| `ffT_reset.vhd`, `ffT_preset.vhd`, `ffD_reset.vhd` | Biestables T y D con *reset* o *preset* y habilitación de reloj (`ce`) |
| `counter.vhd` | Contador: instancia los cuatro biestables y sus ecuaciones de excitación |
| `dec7seg.vhd` | Decodificador de BCD a display de 7 segmentos |
| `system.vhd` | Entidad principal que conecta el contador con el decodificador |

**Tecnologías:** VHDL · Vivado · FPGA
