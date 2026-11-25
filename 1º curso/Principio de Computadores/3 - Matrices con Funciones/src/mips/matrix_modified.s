# Práctica 3 Principio de Computadores
# Autor: Adrián Castro Rodríguez
# Fecha: 11 abr 2024

# // Solución PR3 curso 23-24
# // Manejo de matrices con funciones.
# // Autor: Alberto Hamilton Castro
# // Fecha: 2024-03-21
#
# #include <iostream>
# #include <iomanip>
# #include <cmath>
# #include <tuple>
#
# typedef struct {
#   int nFil;
#   int nCol;
#   float elementos[];
# } structMat;
#
#
# structMat mat1 {
#   6,
#   6,
#   {
#     11.11, 12.12, 13.13, 14.14, 15.15, 16.16,
#     21.21, 22.22, 23.23, 24.24, 25.25, 26.26,
#     31.31, 32.32, 33.33, 34.34, 35.35, 36.36,
#     41.41, 42.42, 43.43, 44.44, 45.45, 46.46,
#     51.51, 52.52, 53.53, 54.54, 55.55, 56.56,
#     61.61, 62.62, 63.63, 64.64, 65.65, 66.66
#   }
# };
#
# structMat mat2 {
#   7,
#   10,
#   {
#     -36.886, -58.201,  78.671,  19.092, -50.781,  33.961, -59.511, 12.347,  57.306,  -1.938,
#     -86.858, -81.852,  54.623, -22.574,  88.217,  64.374,  52.312, 47.918, -83.549,  19.041,
#      4.255, -36.842,  82.526,  27.394,  56.527,  39.448,  18.429, 97.057,  76.933,  14.583,
#     67.79 ,  -9.861, -96.191,  32.369, -18.494, -43.392,  39.857, 80.686, -36.87 , -17.786,
#     30.073,  89.938,  -6.889,  64.601, -85.018,  70.559, -48.853, -62.627, -60.147,  -5.524,
#     84.323, -51.718,  93.127, -10.757,  32.119,  98.214,  69.471, 73.814,   3.724,  57.208,
#     -41.528, -17.458, -64.226, -71.297, -98.745,   7.095, -79.112, 33.819,  63.531, -96.181
#   }
# };
#
# structMat mat3 {
#   1,
#   8,
#   {
#     -36.52,  35.3 ,  79.05, -58.69, -55.23, -19.44, -88.63, -93.61
#   }
# };
#
# structMat mat4 {
#   16,
#   1,
#   { -90.57, -65.11, -58.21, -73.23, -89.38, -79.25,  16.82,  66.3 ,
#     -96.14, -97.16, -24.66,   5.27, -33.5 , -13.09,  27.13, -74.83 }
# };
#
# structMat mat5 {
#   1,
#   1,
#   { 78.98 }
# };
#
# structMat mat6 {
#   0,
#   0,
#   { 0 }
# };
#
# float infinito = INFINITY;
#
# void print_mat(structMat* mat) {
#   int nFil = mat->nFil;
#   int nCol = mat->nCol;
#   float* elem = mat->elementos;
#   std::cout << "\n\nLa matriz tiene dimension " << nFil << 'x' << nCol << '\n';
#   for(int f = 0; f < nFil; f++) {
#     for(int c = 0; c < nCol; c++) {
#       std::cout << elem[f*nCol + c] << ' ';
#     }
#     std::cout << '\n';
#   }
#   std::cout << '\n';
# }
#
# void change_elto(structMat* mat, int indF, int indC, float valor) {
#   int numCol = mat->nCol;
#   mat->elementos[indF * numCol + indC] = valor;
# }
#
# void swap(float* e1, float* e2) {
#   float temp1 = *e1;
#   float temp2 = *e2;
#   *e1 = temp2;
#   *e2 = temp1;
# }
#
# void intercambia(structMat* mat, int indF, int indC) {
#   int numCol = mat->nCol;
#   int numFil = mat->nFil;
#   float* datos = mat->elementos;
#   float* e1 = &datos[indF * numCol + indC];
#   float* e2 = &datos[(numFil - indF - 1) * numCol + (numCol - indC - 1)];
#   swap(e1, e2);
# }
#
# std::tuple<float, int, int> find_min(structMat* mat) {
#   int numCol = mat->nCol;
#   int numFil = mat->nFil;
#   float* datos = mat->elementos;
#   float min = infinito;
#   int fmin = -1;
#   int cmin = -1;
#   for(int f = 0; f < numFil; f++) {
#     for(int c = 0; c < numCol; c++) {
#       float valor = datos[f * numCol + c];
#       if (valor < min) {
#         min = valor;
#         fmin = f;
#         cmin = c;
#       }
#     }
#   }
#   return {min, fmin, cmin};
# }
#
# int main() {
#   std::cout << std::fixed << std::setprecision(8);  // Ignorar
#   std::cout << "\nComienza programa manejo matrices con funciones\n";
#
#   structMat* matTrabajo = &mat1;
#   while(true) {
#     print_mat(matTrabajo);
#     std::cout <<
#     "(0) Terminar el programa\n"
#     "(1) Cambiar la matriz de trabajo\n"
#     "(3) Cambiar el valor de un elemento\n"
#     "(4) Intercambiar un elemento con su opuesto\n"
#     "(7) Encontrar el minimo\n"
#     "\nIntroduce opción elegida: ";
#
#     int opcion;
#     std::cin >> opcion;
#
#
#     if(opcion == 0) {
#       break;
#     }
#
#     // Opción 1 ////////////////////////////////////////////////////////////
#     if(opcion == 1) {
#       std::cout << "\nElije la matriz de trabajo (1..6): ";
#       int matT;
#       std::cin >> matT;
#       if (matT == 1) {
#         matTrabajo = &mat1;
#         continue;  // volvemos al principio del bucle
#       }
#       if (matT == 2) {
#         matTrabajo = &mat2;
#         continue;  // volvemos al principio del bucle
#       }
#       if (matT == 3) {
#         matTrabajo = &mat3;
#         continue;  // volvemos al principio del bucle
#       }
#       if (matT == 4) {
#         matTrabajo = &mat4;
#         continue;  // volvemos al principio del bucle
#       }
#       if (matT == 5) {
#         matTrabajo = &mat5;
#         continue;  // volvemos al principio del bucle
#       }
#       if (matT == 6) {
#         matTrabajo = &mat6;
#         continue;  // volvemos al principio del bucle
#       }
#       std::cout << "Numero de matriz de trabajo incorrecto\n";
#       continue;  // volvemos al principio del bucle
#     }
#
#     // Opción 3  y  4 //////////////////////////////////////////////////////////
#     if(opcion == 3 || opcion == 4) {
#       std::cout << "\nIndice de fila: ";
#       int indFil;
#       std::cin >> indFil;
#       if ((indFil < 0) || (indFil >= matTrabajo->nFil)) {
#         std::cerr << "Error: dimension incorrecta.  Numero de fila incorrecto\n";
#         continue;  // volvemos al principio del bucle
#       }
#       std::cout << "Indice de columna: ";
#       int indCol;
#       std::cin >> indCol;
#       if ((indCol < 0) || (indCol >= matTrabajo->nCol)){
#         std::cerr << "Error: dimension incorrecta.  Numero de columna incorrecto\n";
#         continue;  // volvemos al principio del bucle
#       }
#
#       if (opcion == 3) {
#         std::cout << "Nuevo valor para el elemento: ";
#         float valor;
#         std::cin >> valor;
#         change_elto(matTrabajo, indFil, indCol, valor);
#       }
#       if(opcion == 4) {
#         intercambia(matTrabajo, indFil, indCol);
#       }
#
#       continue;
#     }
#
#     // Opción 7 ////////////////////////////////////////////////////////////
#     if(opcion == 7) {
#       float valorMin;
#       int filaMin;
#       int columnaMin;
#       std::tie(valorMin, filaMin, columnaMin) = find_min(matTrabajo);
#       std::cout << "\nEl valor minimo esta en (" << filaMin << ','
#         << columnaMin <<") con valor " << valorMin;
#       continue;
#     }
#
#     // Opción Incorrecta ///////////////////////////////////////////////////////
#     std::cout << "Error: opcion incorrecta\n";
#   }
#   std::cout << "\nTermina el programa\n";
# }

# Asignación de variables a registros (main):
# matTrabajo    -> $s0
# opcion        -> $s1
# indFil        -> $s2
# indCol      	-> $s3
# valor         -> $f20
# valorMin      -> $f21
# filaMin       -> $s4
# columnaMin    -> $s5
# infinito      -> $f22

# Constantes
nFil = 0         # El desplazamiento al campo dentro de la estructura
nCol = 4         # El desplazamiento al campo dentro de la estructura
elementos = 8    # El desplazamiento al campo dentro de la estructura
sizeF = 4        # Número de bytes de un float
LF = 10          # Caracter salto de línea

	.data

# Matrices
mat1:
	  .word 6
	  .word	6
	  .float	11.11, 12.12, 13.13, 14.14, 15.15, 16.16,
	  .float	21.21, 22.22, 23.23, 24.24, 25.25, 26.26,
	  .float	31.31, 32.32, 33.33, 34.34, 35.35, 36.36,
	  .float	41.41, 42.42, 43.43, 44.44, 45.45, 46.46,
	  .float	51.51, 52.52, 53.53, 54.54, 55.55, 56.56,
	  .float	61.61, 62.62, 63.63, 64.64, 65.65, 66.66

mat2:
	  .word	7
	  .word	10
	  .float	-36.886, -58.201,  78.671,  19.092, -50.781,  33.961, -59.511, 12.347,  57.306,  -1.938,
	  .float	-86.858, -81.852,  54.623, -22.574,  88.217,  64.374,  52.312, 47.918, -83.549,  19.041,
	  .float	4.255, -36.842,  82.526,  27.394,  56.527,  39.448,  18.429, 97.057,  76.933,  14.583,
	  .float	67.79 ,  -9.861, -96.191,  32.369, -18.494, -43.392,  39.857, 80.686, -36.87 , -17.786,
	  .float	30.073,  89.938,  -6.889,  64.601, -85.018,  70.559, -48.853, -62.627, -60.147,  -5.524,
	  .float	84.323, -51.718,  93.127, -10.757,  32.119,  98.214,  69.471, 73.814,   3.724,  57.208,
	  .float	-41.528, -17.458, -64.226, -71.297, -98.745,   7.095, -79.112, 33.819,  63.531, -96.181

mat3:
	  .word	1
	  .word	8
	  .float	-36.52,  35.3 ,  79.05, -58.69, -55.23, -19.44, -88.63, -93.61

mat4:
	  .word	16
	  .word	1
	  .float	-90.57, -65.11, -58.21, -73.23, -89.38, -79.25,  16.82,  66.3
	  .float	-96.14, -97.16, -24.66,   5.27, -33.5 , -13.09,  27.13, -74.83

mat5:
	  .word	1
	  .word	1
	  .float	78.98

mat6:
	  .word	0
	  .word	0
	  .float	0.0

# Infinito
infinito:          .word     0x7F800000

# Cadenas de caracteres
str_titulo:        .asciiz "\nComienza programa manejo matrices con funciones\n"
str_menu:          .ascii  "(0) Terminar el programa\n"
                   .ascii  "(1) Cambiar la matriz de trabajo\n"
                   .ascii  "(3) Cambiar el valor de un elemento\n"
                   .ascii  "(4) Intercambiar un elemento con su opuesto\n"
                   .ascii  "(7) Encontrar el minimo\n"
                   .ascii  "(8) Suma el perímetro\n"
                   .asciiz "\nIntroduce opción elegida: "
str_errorOpc:      .asciiz "Error: opcion incorrecta\n"
str_termina:       .asciiz "\nTermina el programa\n"
str_elijeMat:      .asciiz "\nElije la matriz de trabajo (1..6): "
str_numMatMal:     .asciiz "Numero de matriz de trabajo incorrecto\n"
str_errorFil:      .asciiz "Error: dimension incorrecta.  Numero de fila incorrecto\n"
str_errorCol:      .asciiz "Error: dimension incorrecta.  Numero de columna incorrecto\n"
str_indFila:       .asciiz "\nIndice de fila: "
str_indCol:        .asciiz "Indice de columna: "
str_nuevoValor:    .asciiz "Nuevo valor para el elemento: "
str_valMin:        .asciiz "\nEl valor minimo esta en ("
str_conValor:      .asciiz ") con valor "
str_matTiene:      .asciiz "\n\nLa matriz tiene dimension "
str_inf:           .asciiz "inf"
str_sumaPerimetro: .asciiz "\nLa suma de los elementos del perímetro es "

     .text

# imprimir matriz
# nFil        -> $s0
# nCol        -> $s1
# &elem[0]    -> $s2
# f           -> $s3
# c           -> $s4
print_mat:
    # push
    addi    $sp, $sp, -24                   # se reservan 24 bytes (6 registros)
    sw      $ra, 0($sp)                     # se guarda $ra
    sw      $s0, 4($sp)                     # se guarda $s0
    sw      $s1, 8($sp)                     # se guarda $s1
    sw      $s2, 12($sp)                    # se guarda $s2
    sw      $s3, 16($sp)                    # se guarda $s3
    sw      $s4, 20($sp)                    # se guarda $s4
    # fin push
    lw      $s0, nFil($a0)                  # $s0 = nFil
    lw      $s1, nCol($a0)                  # $s1 = nCol
    move    $s2, $a0                        # $s2 = structMat*
    addi    $s2, $s2, elementos             # $s2 = &elem[0]
    # std::cout << "\n\nLa matriz tiene dimension " << nFil << 'x' << nCol << '\n';
    li      $v0, 4
    la      $a0, str_matTiene
    syscall
    li      $v0, 1
    move    $a0, $s0
    syscall
    li      $v0, 11
    li      $a0, 'x'
    syscall
    li      $v0, 1
    move    $a0, $s1
    syscall
    li      $v0, 11
    li      $a0, LF
    syscall
    # fin std::cout
    li      $s3, 0                          # $s3 = 0 (iterador filas f)
    li      $s4, 0                          # $s4 = 0 (iterador columnas c)
    for_1:
        li      $s4, 0                      # $s4 = 0 (se actualiza el iterador de las columnas cada vez que se sale de for_2)
        li      $t0, sizeF                  # $t4 = sizeF
        mul     $t0, $t0, $s0               # el tamaño de nFil tiene que estar en bytes para la comparación
        bge     $s3, $t0, print_mat_fin     # if f < nFil then go to print_mat_fin
    for_2:
        li      $t0, sizeF                  # $t4 = sizeF
        mul     $t0, $t0, $s1               # el tamaño de nCol tiene que estar en bytes para la comparación
        bge     $s4, $t0, for_2_end         # if c < nCol then go to for_1
        # std::cout << elem[f * nCol + c] << ' ';
        move    $t0, $s2                    # $t0 = &elem[0]
        mul     $t1, $s3, $s1               # $t1 = f * nCol
        add     $t0, $t0, $t1               # $t0 = &elem[f * nCol]
        add     $t0, $t0, $s4               # $t0 = &elem[f * nCol + c]
        l.s     $f12, 0($t0)                # $f12 = elem[f * nCol + c]
        li      $v0, 2
        syscall
        li      $v0, 11
        li      $a0, ' '
        syscall
        # fin std::cout
        addi    $s4, $s4, sizeF             # c++
        b       for_2                       # branch to for_2
    for_2_end:
        # std::cout << '\n';
        li      $v0, 11
        li      $a0, LF
        syscall
        # fin std::cout
        addi    $s3, $s3, sizeF             # f++
        b       for_1                       # branch to for_1
    print_mat_fin:
        # std::cout << '\n';
        li      $v0, 11
        li      $a0, LF
        syscall
        # fin std::cout
        # pop
        lw      $ra, 0($sp)                 # se restablece $ra
        lw      $s0, 4($sp)                 # se restablece $s0
        lw      $s1, 8($sp)                 # se restablece $s1
        lw      $s2, 12($sp)                # se restablece $s2
        lw      $s3, 16($sp)                # se restablece $s3
        lw      $s4, 20($sp)                # se restablece $s4
        addi    $sp, $sp, 24                # se restablece el puntero de pila
        # fin pop
        jr      $ra                         # return

# modificar elemento
# &elem[0]    -> $a0
# indF        -> $a1
# indC        -> $a2
# nCol        -> $a3
# valor       -> $f12
change_elto:
    lw      $a3, nCol($a0)                  # $a3 = nCol
    addi    $a0, $a0, elementos             # $a0 = &elem[0]
    mul     $t0, $a1, $a3                   # $t0 = indF * nCol
    add     $t0, $t0, $a2                   # $t0 = indF * nCol + indC
    li      $t1, sizeF                      # $t1 = sizeF
    mul     $t0, $t0, $t1                   # se multiplica por el tamaño de un float
    add     $t0, $t0, $a0                   # $t0 = &elementos[indF, indC]
    s.s     $f12, 0($t0)                    # elementos[indF * numCol + indC] = valor
    change_elto_fin:
        jr      $ra                         # return

# intercambiar dos elementos
# e1       -> $a0
# e2       -> $a1
# temp1    -> $f12
# temp2    -> $f13
swap:
    l.s     $f12, 0($a0)                    # temp1 = *e1
    l.s     $f13, 0($a1)                    # temp2 = *e2
    s.s     $f12, 0($a1)                    # *e1 = temp2
    s.s     $f13, 0($a0)                    # *e2 = temp1
    swap_fin:
        jr      $ra                         # return

# intercambiar un elemento por su diametralmente opuesto
# &elem[0]    -> $a0
# indF        -> $a1
# indC        -> $a2
# nFil        -> $t0
# nCol        -> $t1
# e1          -> $t2
# e2          -> $t3
intercambia:
    # push
    addi    $sp, $sp, -4                    # se reservan 4 bytes (1 registros)
    sw      $ra, 0($sp)                     # se guarda $ra
    # fin push
    li      $t4, sizeF                      # $t4 = sizeF
    lw      $t0, nFil($a0)                  # $t0 = nFil
    lw      $t1, nCol($a0)                  # $t1 = nCol
    addi    $a0, $a0, elementos             # $a0 = &elem[0]
    mul     $t2, $a1, $t1                   # $t2 = indF * nCol
    add     $t2, $t2, $a2                   # $t2 = indF * nCol + indC
    mul     $t2, $t2, $t4                   # se multiplica por el tamaño de un float
    add     $t2, $t2, $a0                   # $t2 = &elementos[indF, indC]
    sub     $t3, $t0, $a1                   # $t3 = nFil - indF
    addi    $t3, $t3, -1                    # $t3 = nFil - indF - 1
    mul     $t3, $t3, $t1                   # $t3 = (nFil - indF - 1) * nCol
    add     $t3, $t3, $t1                   # $t3 = (nFil - indF - 1) * nCol + nCol
    sub     $t3, $t3, $a2                   # $t3 = (nFil - indF - 1) * nCol + nCol - indC
    addi    $t3, $t3, -1                    # $t3 = (nFil - indF - 1) * nCol + nCol - indC - 1
    mul     $t3, $t3, $t4                   # se multiplica por el tamaño de un float
    add     $t3, $t3, $a0                   # $t3 = &elementos[indF, indC]
    move    $a0, $t2                        # $a0 = e1
    move    $a1, $t3                        # $a1 = e2
    jal     swap                            # jump to swap
    intercambia_fin:
        # pop
        lw      $ra, 0($sp)                 # se restablece $ra
        addi    $sp, $sp, 4                 # se restablece el puntero de pila
        # fin pop
        jr      $ra                         # return

# calcular el mínimo de la matriz
# &elem[0]    -> $a0
# nFil        -> $a1
# nCol        -> $a2
# min         -> $f12
# fmin        -> $t0
# cmin        -> $t1
# size        -> $t2
# i           -> $t3
# valor       -> $f13
find_min:        .ascii  "(8) Suma el perímetro\n"
    lw      $a1, nFil($a0)                  # $a1 = nFil
    lw      $a2, nCol($a0)                  # $a2 = nCol
    addi    $a0, $a0, elementos             # $a0 = &elem[0]
    # $f12 = infinito (conversión de entero a flotante de simple precisión)
    lw      $a3, infinito
    mtc1    $a3, $f12
    cvt.s.w $f12, $f12
    # fin de la conversión
    li      $t0, -1                         # fmin = -1
    li      $t1, -1                         # cmin = -1
    mul     $t2, $a1, $a2                   # size = nFil * nCol
    li      $t4, sizeF                      # $t4 = sizeF
    mul     $t2, $t2, $t4                   # el tamaño de size tiene que estar en bytes para la comparación
    li      $t3, -4                         # $t4 = -sizeF (se pone i a -4 para poder actualizarlo al principio del bucle en vez de al final)
    for:
        addi    $t3, $t3, sizeF             # i++
        bge     $t3, $t2, find_min_fin      # if i < size then go to find_min_fin
        move    $t4, $a0                    # $t4 = &elem[0]
        add     $t4, $t4, $t3               # $t4 = &elem[i]
        l.s     $f13, 0($t4)                # $f13 = elem[i]
        if_min:
            c.lt.s  $f13, $f12              # if valor > min
            bc1f    for                     # then go to for
            mov.s   $f12, $f13              # min = valor
            # cálculo de columna (cmin = pos % nCol)
            li      $t5, sizeF              # $t5 = sizeF
            div     $t4, $t3, $t5           # $t4 = i / sizeF = pos
            div     $t4, $a2                # pos / nCol
            mfhi    $t1                     # cmin = pos % nCol
            # fin del cálculo
            # cálculo de fila (fmin = (pos - cmin) / nCol)
            sub     $t5, $t4, $t1           # pos - cmin
            div     $t0, $t4, $a2           # fmin = (pos - cmin) / nCol
            # fin del cálculo
            b       for                     # branch to for
    find_min_fin:
        mov.s   $f0, $f12                   # $f0 = min
        move    $v0, $t0                    # $v0 = fmin
        move    $v1, $t1                    # $v1 = cmin
        jr      $ra                         # return

#Modificación PR3: Sumar los elementos del perímetro de la matriz
#Para ello se creará la función perímetro. Recibirá la dirección de comienzo de la strucMat. 
#Recorrerá los elementos del perímetro de la matriz devolviendo el resultado de la suma de los elementos.
#En el programa principal se añadirá una opción (8) que invocará a suma perímetro con la matriz de trabajo 
# actual e imprime el valor devuelto por la función. 
#float suma_perimetro(structMat* mat) {
#  int numCol = mat->nCol;
#  int numFil = mat->nFil;
#  float* datos = mat->elementos;
#  float suma = 0;
#  // Suma primera y última fila
#  for (int c = 0; c < numCol; c++) {
#     suma += datos[c];
#     suma += datos[(numFil - 1) * numCol + c];
#  }
#  // Suma primera y última columna (a excepción de primer y último elemento)
#  for (int f = 1; f < numFil-1; f++) {
#    suma += datos[f * numCol];
#    suma += datos[f * numCol + numCol - 1];
#  }
#  std::cout << "\nLa suma de los elementos del perímetro es " << suma;
#  return suma;
#}
#    // Opción 8 ////////////////////////////////////////////////////////////
#    if(opcion == 8) {
#        float suma = suma_perimetro(matTrabajo);
#        continue;
#    }

suma_perimetro:
# datos		-> $a0
# numCol	-> $a1
# numFil	-> $a2
# suma		-> $f0
# c		-> $t0
# f		-> $t1
# sizeF		-> $t4

#  int numCol = mat->nCol;
	lw	$a1, nCol($a0)
#  int numFil = mat->nFil;
	lw	$a2, nFil($a0)
#  float* datos = mat->elementos;
	addi	$a0, $a0, elementos
#  float suma = 0;
	li.s	$f0, 0.0
	li	$t0, -1
	li	$t1, 0
	li	$t4, sizeF

#  for (int c = 0; c < numCol; c++)
	for_c:
		addi	$t0, $t0, 1
		bge	$t0, $a1, for_f

#     suma += datos[c];
		mul	$t2, $t0, $t4
		add	$t2, $t2, $a0
		l.s	$f4, 0($t2)
		add.s	$f0, $f0, $f4

#     suma += datos[(numFil - 1) * numCol + c];
		addi	$t2, $a2, -1
		mul	$t2, $t2, $a1
		add	$t2, $t2, $t0
		mul	$t2, $t2, $t4
		add	$t2, $t2, $a0
		l.s	$f4, 0($t2)
		add.s	$f0, $f0, $f4

		b	for_c

#  for (int f = 1; f < numFil-1; f++)
	for_f:
		addi	$t1, $t1, 1
		addi	$t2, $a2, -1
		bge	$t1, $t2, return

#    suma += datos[f * numCol];
		mul	$t2, $t1, $a1
		mul	$t2, $t2, $t4
		add	$t2, $t2, $a0
		l.s	$f4, 0($t2)
		add.s	$f0, $f0, $f4

#     suma += datos[(numFil - 1) * numCol + c];
		mul	$t2, $t1, $a1
		add	$t2, $t2, $a1
		addi	$t2, $t2, -1
		mul	$t2, $t2, $t4
		add	$t2, $t2, $a0
		l.s	$f4, 0($t2)
		add.s	$f0, $f0, $f4

		b	for_f

	return:
		jr	$ra

main:
    # std::cout << "\nComienza programa manejo matrices con funciones\n";
    li      $v0, 4
    la      $a0, str_titulo
    syscall
    # fin std::cout
    la      $s0, mat1                       # matTrabajo = &mat1

while:
    move    $a0, $s0                        # $a0 = matTrabajo
    jal     print_mat                       # jump to print_mat
    # std::cout <<
    # "(0) Terminar el programa\n"
    # "(1) Cambiar la matriz de trabajo\n"
    # "(3) Cambiar el valor de un elemento\n"
    # "(4) Intercambiar un elemento con su opuesto\n"
    # "(7) Encontrar el minimo\n"
    # "\nIntroduce opción elegida: ";
    li      $v0, 4
    la      $a0, str_menu
    syscall
    # fin std::cout
    # std::cin >> opcion;
    li      $v0, 5
    syscall
    move      $s1, $v0                      # $s1 = opcion
    # fin std::cin

if:                                         # se comprueba la opción seleccionada y se salta a donde corresponda
    beqz    $s1, while_fin
    li      $t0, 1
    beq     $t0, $s1, opcion_1
    li      $t0, 3
    beq     $t0, $s1, opcion_34
    li      $t0, 4
    beq     $t0, $s1, opcion_34
    li      $t0, 7
    beq     $t0, $s1, opcion_7
    li      $t0, 8
    beq     $t0, $s1, opcion_8
    # std::cout << "Error: opcion incorrecta\n";
    li      $v0, 4
    la      $a0, str_errorOpc
    syscall
    # fin std::cout
    b       while                           # branch to while

opcion_1:
    # std::cout << "\nElije la matriz de trabajo (1..6): ";
    li      $v0, 4
    la      $a0, str_elijeMat
    syscall
    # fin std::cout
    # std::cin >> matT;
    li      $v0, 5
    syscall
    move    $t0, $v0                        # $t0 = matT
    # fin std::cin
    if_mat:                                 # se comprueba el número seleccionado y se asigna la matriz correspondiente
        li      $t1, 1
        beq     $t0, $t1, mat_1
        li      $t1, 2
        beq     $t0, $t1, mat_2
        li      $t1, 3
        beq     $t0, $t1, mat_3
        li      $t1, 4
        beq     $t0, $t1, mat_4
        li      $t1, 5
        beq     $t0, $t1, mat_5
        li      $t1, 6
        beq     $t0, $t1, mat_6
        # std::cout << "Numero de matriz de trabajo incorrecto\n";
        li      $v0, 4
        la      $a0, str_numMatMal
        syscall
        # fin std::cout
        b       while                       # branch to while
        mat_1:
            la      $s0, mat1               # matTrabajo = &mat1
            b       while                   # branch to while
        mat_2:
            la      $s0, mat2               # matTrabajo = &mat2
            b       while                   # branch to while
        mat_3:
            la      $s0, mat3               # matTrabajo = &mat3
            b       while                   # branch to while
        mat_4:
            la      $s0, mat4               # matTrabajo = &mat4
            b       while                   # branch to while
        mat_5:
            la      $s0, mat5               # matTrabajo = &mat5
            b       while                   # branch to while
        mat_6:
            la      $s0, mat6               # matTrabajo = &mat6
            b       while                   # branch to while

opcion_34:
    # std::cout << "\nIndice de fila: ";
    li      $v0, 4
    la      $a0, str_indFila
    syscall
    # fin std::cout
    # std::cin >> indFil;
    li      $v0, 5
    syscall
    move    $s2, $v0                        # $s2 = indFil
    # fin std::cin
    if_fil_1:
        bgez    $s2, if_fil_2               # if indFil >= 0 then go to if_fil_2
        # std::cerr << "Error: dimension incorrecta.  Numero de fila incorrecto\n";
        li      $v0, 4
        la      $a0, str_errorFil
        syscall
        # fin std::cout
        b       while                       # branch to while
    if_fil_2:
        lw      $t0, nFil($s0)	            # $t0 = nFil
        blt     $s2, $t0, if_fil_fin	      # if indFil < nFil then go to if_fil_fin
        # std::cerr << "Error: dimension incorrecta.  Numero de fila incorrecto\n";
        li      $v0, 4
        la      $a0, str_errorFil
        syscall
        # fin std::cout
        b       while                       # branch to while
if_fil_fin:
    # std::cout << "Indice de columna: ";
    li      $v0, 4
    la      $a0, str_indCol
    syscall
    # fin std::cout
    # std::cin >> indCol;
    li      $v0, 5
    syscall
    move    $s3, $v0                        # $s3 = indCol
    # fin std::cin
    if_col_1:
        bgez    $s3, if_col_2               # if indCol >= 0 then go to if_col_2
        # std::cerr << "Error: dimension incorrecta.  Numero de fila incorrecto\n";
        li      $v0, 4
        la      $a0, str_errorCol
        syscall
        # fin std::cout
        b       while                       # branch to while
    if_col_2:
        lw      $t0, nCol($s0)              # $t0 = nColl
        blt     $s3, $t0, if_col_fin        # if indCol < nCol then go to if_col_fin
        # std::cerr << "Error: dimension incorrecta.  Numero de columna incorrecto\n";
        li      $v0, 4
        la      $a0, str_errorCol
        syscall
        # fin std::cout
        b       while                       # branch to while
if_col_fin:                                 # se elige entre la opción 3 y 4
    li      $t0, 3
    beq     $s1, $t0, opcion_3
    b       opcion_4

opcion_3:
    # std::cout << "Nuevo valor para el elemento: ";
    li      $v0, 4
    la      $a0, str_nuevoValor
    syscall
    # fin std::cout
    # std::cin >> valor;
    li      $v0, 6
    syscall
    mov.s   $f20, $f0                       # $f20 = valor
    # fin std::cin
    move    $a0, $s0                        # $a0 = matTrabajo
    move    $a1, $s2                        # $a1 = indFil
    move    $a2, $s3                        # $a2 = indCol
    mov.s   $f12, $f20                      # $f12 = valor
    jal     change_elto                     # jump to change_elto
    b       while                           # branch to while

opcion_4:
    move    $a0, $s0                        # $a0 = matTrabajo
    move    $a1, $s2                        # $a1 = indFil
    move    $a2, $s3                        # $a2 = indCol
    jal     intercambia                     # jump to intercambia
    b       while                           # branch to while

opcion_7:
    move    $a0, $s0                        # $a0 = matTrabajo
    jal     find_min                        # jump to find_min
    mov.s   $f21, $f0                       # $f21 = valorMin
    move    $s4, $v0                        # $s4 = filaMin
    move    $s5, $v1                        # $s5 = columnaMin
    # std::cout << "\nEl valor minimo esta en (" << filaMin << ',' << columnaMin << ") con valor " << valorMin;
    li      $v0, 4
    la      $a0, str_valMin
    syscall
    li      $v0, 1
    move    $a0, $s4
    syscall
    li      $v0, 11
    li      $a0, ','
    syscall
    li      $v0, 1
    move    $a0, $s5
    syscall
    li      $v0, 4
    la      $a0, str_conValor
    syscall
    if_inf:                                 # si no hay mínimo se imprime la cadena inf
        # $f22 = infinito (conversión de entero a flotante de simple precisión)
        lw      $t0, infinito
        mtc1    $t0, $f22
        cvt.s.w $f22, $f22
        # fin de la conversión
        c.eq.s  $f21, $f22                  # if valorMin == inf
        bc1t    print_inf                   # then go to print_inf
        li      $v0, 2
        mov.s   $f12, $f21
        syscall
        # fin std::cout
        b       while                       # branch to while
    print_inf:
        li      $v0, 4
        la      $a0, str_inf
        syscall
        # fin std::cout
        b       while                       # branch to while

opcion_8:
    move    $a0, $s0
    jal     suma_perimetro
    mov.s   $f20, $f0

    li      $v0, 4
    la      $a0, str_sumaPerimetro
    syscall

    mov.s   $f12, $f20
    li      $v0, 2
    syscall

    li      $v0, 11
    li      $a0, LF
    syscall

    b       while

while_fin:
    # std::cout << "\nTermina el programa\n";
    li      $v0, 4
    la      $a0, str_termina
    syscall
    # fin std::cout
    li      $v0, 10                         # fin del
    syscall                                 # programa
