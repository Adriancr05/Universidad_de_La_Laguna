# PR1. PRINCIPIO DE COMPUTADORES.
# Autor: Adrián Castro Rodríguez
# Fecha ultima modificacion: 21 feb 2024

# #include <iostream>
# #include <iomanip>
#
# int main(int argc, char *argv[])
# {
#     double error = 0;
#     double e = 1; // 1/0!
#     double fact = 1; // 0!
#     double numterminos = 1;
#     double ultimo_termino = 1; ; // 1/0!
#
#     std::cout << "\nPR1: Principio de computadores.\n";
#     do {
#         std::cout << "\nIntroduzca maximo error permitido: ";
#         std::cin >> error;
#         if (!(error >= 0.00001 && error < 1))
#             std::cout << "\nError: el dato introducido debe cumplir 0.00001 <= dato < 1\n";
#         else break;
#     } while (true);
#
#     while (ultimo_termino >= error) {
#         fact *= numterminos;
#         ultimo_termino = 1/fact;
#         e += ultimo_termino;
#         numterminos++;
#     }
#     std::cout <<  "\nNumero e: ";
#     std::cout << std::fixed << std::setprecision(17) << e;
#     std::cout << "\nNumero de terminos: " << int(numterminos);
#     std::cout << "\nPR1: Fin del programa.\n";
#     return 0;
# }

# Asignación de variables a registros:
# error             -> $f20
# e                 -> $f22
# fact              -> $f24
# numterminos       -> $f26
# ultimo_termino    -> $f28

	.data

titulo:		.asciiz "\nPR1: Principio de computadores.\n"
pet:		.asciiz "\nIntroduzca maximo error permitido: "
caderr:		.asciiz "\nError: el dato introducido debe cumplir 0.00001 <= dato < 1\n"
cade:		.asciiz "\nNumero e: "
cadnt:		.asciiz "\nNumero de terminos: "
cadfin:		.asciiz "\nPR1: Fin del programa.\n"

	.text

main:

    li.d    $f20,0.0
    li.d    $f22,1.0
    li.d    $f24,1.0
    li.d    $f26,1.0
    li.d    $f28,1.0

    li      $v0,4
    la		$a0,titulo
    syscall

do_while:

    li      $v0,4
    la		$a0,pet
    syscall

    li      $v0,7
    syscall
    mov.d   $f20,$f0

if_1:

    li.d    $f4,0.00001
    c.lt.d  $f20,$f4
    bc1f    if_2

    li      $v0,4
    la		$a0,caderr
    syscall

    b		do_while

if_2:

    li.d    $f4,1.0
    c.lt.d	$f20,$f4
    bc1t    while

    li      $v0,4
    la		$a0,caderr
    syscall

    b		do_while

while:

    c.lt.d  $f28,$f20
    bc1t    while_end

    li.d    $f4,1.0
    mul.d   $f24,$f24,$f26
    div.d   $f28,$f4,$f24
    add.d   $f22,$f22,$f28
    add.d   $f26,$f26,$f4

    b       while

while_end:

    li      $v0,4
    la		$a0,cade
    syscall

    li      $v0,3
    mov.d   $f12,$f22
    syscall

    li      $v0,4
    la		$a0,cadnt
    syscall

    li      $v0,3
    mov.d   $f12,$f26
    syscall

    li      $v0,4
    la		$a0,cadfin
    syscall

    li		$v0,10
    syscall
