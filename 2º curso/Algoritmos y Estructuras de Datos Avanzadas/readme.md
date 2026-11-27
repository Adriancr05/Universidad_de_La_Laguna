# Algoritmos y Estructuras de Datos Avanzadas

| **Curso**        | 2º · 2º cuatrimestre · 2024/2025     |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria                 |
| **Departamento** | Ingeniería Informática y de Sistemas |

Continuación de [Algoritmos y Estructuras de Datos](../../1º%20curso/Algoritmos%20y%20Estructuras%20de%20Datos) de primero. La primera parte profundiza en la **programación orientada a objetos en C++**: sobrecarga de operadores, plantillas y su especialización, herencia, polimorfismo dinámico y excepciones. La segunda aplica esas herramientas a las técnicas clásicas de **búsqueda**, **ordenación** y **árboles**, y comprueba empíricamente su complejidad.

## Temario

| Bloque | Contenido |
|--------|-----------|
| I. Estructuras de datos avanzadas con POO | Clases, sobrecarga de operadores, clases derivadas, **plantillas**, excepciones y jerarquías de clases. |
| II. Algoritmos y estructuras de datos | **Búsqueda**: secuencial, binaria y por dispersión (tablas hash). **Ordenación**: métodos cuadráticos (selección, inserción, burbuja), logarítmicos (QuickSort, HeapSort, MergeSort), por incrementos decrecientes y radicales. **Árboles**: ABB, AVL y otras estructuras arbóreas. **Grafos**: representación e implementación de algoritmos básicos. |

## Prácticas

Las tres primeras prácticas construyen paso a paso una biblioteca de **números de tamaño arbitrario**, limitados solo por la memoria. Las tres siguientes implementan las estructuras de búsqueda y ordenación de la teoría.

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Máximo común divisor](1%20-%20Máximo%20Común%20Divisor) | Clases `BigUnsigned` y `BigInteger` con todos sus operadores aritméticos, de comparación y de flujo. Calcula el **MCD** de dos números enormes con el algoritmo de Euclides. |
| 2 | [Racional](2%20-%20Racional) | Las clases pasan a ser **plantillas** con la base de numeración como parámetro (`BigInteger<Base>`), con una **especialización para base 2**. Se añade `BigRational`. |
| 3 | [Calculadora](3%20-%20Calculadora) | Jerarquía polimórfica con la clase abstracta `BigNumber<Base>`, operaciones entre tipos distintos, operadores de conversión y una familia de **excepciones** propias. Incluye una calculadora en **notación polaca inversa**. |
| 4 | [Tablas hash](4%20-%20Tablas%20Hash) | Tabla de dispersión **abierta y cerrada** con funciones de dispersión y de exploración intercambiables. |
| 5 | [Métodos de ordenación](5%20-%20Métodos%20de%20Ordenación) | Inserción, sacudida, **QuickSort**, **HeapSort** y **ShellSort**, con una traza opcional que muestra la secuencia en cada paso. |
| 6 | [Árbol binario](6%20-%20Árbol%20Binario) | Clase abstracta `AB<Key>` de la que derivan el **árbol binario de búsqueda** y el **AVL**, con rotaciones II, DD, ID y DI. |

En las prácticas 4, 5 y 6 las claves son objetos `nif`: números de 8 cifras generados aleatoriamente, con los operadores necesarios para usarlos como clave.

## Proyectos destacados

### 🔢 Números grandes y calculadora RPN (Prácticas 1, 2 y 3)

La calculadora lee de un fichero la base de trabajo, varios números etiquetados con su tipo (`i` entero, `u` sin signo, `r` racional) y expresiones en notación polaca inversa. Gracias al polimorfismo, se pueden operar números de tipos distintos:

```
Base = 16                     Base = 16
N1 = 236i                     N1 = 236i
N2 = AB64u                    N2 = AB64u
N3 = 0r            ──►        N3 = 0r
N4 = 1r                       N4 = 1r
E1 ? N1 N2 +                  E1 = AD9Ai
E2 ? N2 N2 +                  E2 = 156C8u
N0 ? N3 N1 N2 N4 + + +        N0 = AD9Br
```

Los errores (dígito no válido para la base, división por cero, MCD(0, 0), resta impropia de naturales, formato de fichero incorrecto...) se notifican con excepciones que derivan de `BigNumberException`.

### #️⃣ Tabla hash configurable (Práctica 4)

`HashTable<Key, Container>` se especializa según el contenedor de cada posición. Con secuencias dinámicas se obtiene dispersión **abierta**; con bloques de tamaño fijo, dispersión **cerrada**. Las funciones de dispersión y de exploración son jerarquías de clases que se eligen al ejecutar el programa:

```
./hash_table -hash <open|close> -ts <s> -fd <f> [-bs <b>] [-fe <f>]
-fd: 1 Módulo · 2 Basada en la suma · 3 Pseudoaleatoria
-fe: 1 Lineal · 2 Cuadrática · 3 <f> Doble dispersión · 4 Redispersión
```

### 🌳 Árbol AVL con traza de rotaciones (Práctica 6)

Con `-trace y`, el programa muestra el árbol por niveles después de cada inserción, con el factor de balanceo de cada nodo entre paréntesis. Cuando detecta un desbalanceo, muestra también la rotación que lo corrige:

```
Insertar: 1
Desbalanceo:
Nivel 0: [3(2)]
Nivel 1: [2(1)] [·]
Nivel 2: [1(0)] [·]
Rotación II en [3(2)]:
Nivel 0: [2(0)]
Nivel 1: [1(0)] [3(0)]
```

## Compilación y ejecución

Cada práctica tiene su propio `makefile`:

```bash
cd "5 - Métodos de Ordenación"
make
./sort -init random -size 20 -ord 3 -trace y      # QuickSort con traza

cd "../6 - Árbol Binario"
make
./binary_tree -ab avl -init random 10 -trace y
```

Todos los programas aceptan `--help`.

**Tecnologías:** C++17/20 · Make
