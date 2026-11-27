#pragma once  // Evita múltiples inclusiones

#include <vector>
#include <iostream>
#include "usuario.h"     // Incluye la clase Usuario
#include "../comun.h"    // Colores y utilidades compartidas

void ImprimirListaDeContactos(const std::string&);                          // Muestra los contactos del usuario
bool IniciarSesion(std::shared_ptr<Usuario>&);                              // Inicia sesión con validación
void CrearCuenta();                                                         // Crea una nueva cuenta de usuario
bool ComprobarExistencia(const std::string&, const std::string&);          // Verifica si existe un usuario por nombre o correo
bool CorreoValido(const std::string&);                                      // Comprueba si el correo tiene formato válido
void MenuInicioSesion(std::shared_ptr<Usuario>&);                           // Muestra el menú de inicio de sesión
inline void LimpiarPantalla() { system("clear"); };                         // Limpia la terminal (solo Linux/macOS)
void OcultarPasswd(std::string& password);                                  // Oculta la contraseña mientras se escribe
void mostrarMenuAdmin(std::vector<Usuario>& usuarios);                      // Muestra el menú de administración para el rol ADMIN
void GestionarRoles();                                                      // Permite cambiar los roles de los usuarios
std::vector<Usuario> CargarUsuariosDesdeArchivo(const std::string& archivo); // Carga usuarios desde un archivo de texto
void GuardarUsuariosEnArchivo(const std::vector<Usuario>& usuarios, 
                               const std::string& archivo);                 // Guarda los usuarios en un archivo
std::string RolToString(Rol rol);                                           // Convierte un rol (enum) a string
Rol StringToRol(const std::string& rolStr);                                 // Convierte un string a un valor del enum Rol
bool FechaValida(const std::string& fecha);                                 // Calendario para las tareas
void MostrarActividadEquipos(const std::string& usuario_actual, const std::string& rol_usuario);

