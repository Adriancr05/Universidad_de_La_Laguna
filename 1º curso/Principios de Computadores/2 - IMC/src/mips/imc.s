# Práctica 2: Cálculo de IMC
# Alumno: Adrián Castro Rodríguez
# Fecha: 6 mar 2024

# #include <iostream>
#
# using namespace std;
#
# int main() {
#     float peso;
#     int altura;
#
#     while (true) {
#         cout << "Introduzca su peso en kilogramos (0 o menos para salir): ";
#         cin >> peso;
#
#         // Verifica si el peso introducido es 0 o negativo para salir del bucle
#         if (peso <= 0.0) {
#             break;
#         }
#
#         cout << "Introduzca su altura en centímetros: ";
#         cin >> altura;
#
# 	if (altura <= 0)
#             continue;	
#
#         // Convertir altura a metros
#         float alturaEnMetros = altura / 100.0;
#
#         // Cálculo del IMC
#         float imc = peso / (alturaEnMetros * alturaEnMetros);
# 
#         cout << "Su IMC es: " << imc << endl;
#
#         // Clasificación del IMC
#         if (imc < 18.5) {
#             cout << "Categoría: Bajo peso" << endl;
#         } else if (imc >= 18.5 && imc <= 24.9) {
#             cout << "Categoría: Normal" << endl;
#         } else if (imc >= 25 && imc <= 29.9) {
#             cout << "Categoría: Sobrepeso" << endl;
#         } else {
#             cout << "Categoría: Obeso" << endl;
#         }
#
#         cout << endl; // Línea en blanco para separar cada iteración
#     }
#
#     return 0;
# }

# Asignación de registros a variables:
# peso		-> $f20
# altura	-> $s0
# alturaEnMetros-> $f21
# imc		-> $f22

.data
msgPeso:      .asciiz "Introduzca su peso en kilogramos (0 o menos para salir): "
msgAltura:    .asciiz "\nIntroduzca su altura en centímetros: "
msgIMC:       .asciiz "\nSu IMC es: "
msgBajoPeso:  .asciiz "Categoría: Bajo peso\n"
msgNormal:    .asciiz "Categoría: Normal\n"
msgSobrepeso: .asciiz "Categoría: Sobrepeso\n"
msgObeso:     .asciiz "Categoría: Obeso\n"
newline:      .asciiz "\n"

.text

main:

	li	$v0,4
	la	$a0,msgPeso
	syscall

	li	$v0,6
	syscall
	mov.s	$f20,$f0

	li.s	$f4,0.0
	c.le.s	$f20,$f4
	bc1t	exit

	li	$v0,4
	la	$a0,msgAltura
	syscall

	li	$v0,5
	syscall
	move	$s0,$v0

	blez	$s0,main

	mtc1	$s0,$f21
	cvt.s.w	$f21,$f21

	li.s	$f4,100.0
	div.s	$f21,$f21,$f4

	mul.s	$f4,$f21,$f21
	div.s	$f22,$f20,$f4

	li	$v0,4
	la	$a0,msgIMC
	syscall

	li	$v0,2
	mov.s	$f12,$f22
	syscall

	li	$v0,4
	la	$a0,newline
	syscall

if_1:

	li.s	$f4,18.5
	c.lt.s	$f22,$f4
	bc1f	if_2

	li	$v0,4
	la	$a0,msgBajoPeso
	syscall

	b	endl

if_2:

	li.s	$f4,24.9
	c.le.s	$f22,$f4
	bc1f	if_3

	li	$v0,4
	la	$a0,msgNormal
	syscall

	b	endl

if_3:

	li.s	$f4,29.9
	c.le.s	$f22,$f4
	bc1f	else

	li	$v0,4
	la	$a0,msgSobrepeso
	syscall

	b	endl

else:

	li	$v0,4
	la	$a0,msgObeso
	syscall

	b	endl

endl:

	li	$v0,4
	la	$a0,newline
	syscall

	b	main

exit:

	li	$v0,10
	syscall
