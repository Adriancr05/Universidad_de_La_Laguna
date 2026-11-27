/**
 * @file main.cc
 * @brief Menú principal del sistema de gestión de usuarios y documentos.
 */

#include "../comun.h"
#include "../FicherosDeCabecera/funciones.h"

int main() {
  std::ifstream base_de_datos{BASE_DE_DATOS};  // Intenta abrir el archivo de base de datos
  if (!base_de_datos.is_open()) {
    std::cerr << RED << "Ha ocurrido un error con la base de datos, programa en mantenimiento...\n" << RESET;
  }

  int opcion;
  std::shared_ptr<Usuario> usuario;  // Puntero compartido para manejar el usuario activo

  do {
    // Mostrar menú principal
    std::cout << CYAN << "\n===== MENÚ =====\n" << RESET;
    std::cout << BLANCO << "1. Iniciar sesión\n";
    std::cout << "2. Crear cuenta\n";
    std::cout << "3. Salir\n" << RESET;
    std::cout << GRIS << "Seleccione una opción: " << RESET;
    std::cin >> opcion;

    switch (opcion) {
      case 1:
        // Si la sesión es válida, mostrar menú post-login
        if (IniciarSesion(usuario)) {
          MenuInicioSesion(usuario);
        }
        break;
      case 2:
        CrearCuenta();  // Lógica para registrar nuevo usuario
        break;
      case 3:
        LimpiarPantalla();
        std::cout << ORANGE << "👋 Hasta luego.\n" << RESET;
        break;
      case 4:
        // Opción oculta (no aparece en el menú): gestionar roles si el usuario es admin
        if (usuario->GetRol() == "ADMIN") {
          LimpiarPantalla();
          GestionarRoles();
        } else {
          std::cout << RED << "❌ No tienes permisos para gestionar roles.\n" << RESET;
        }
        break;
      default:
        LimpiarPantalla();
        std::cout << RED << "❌ Opción no válida.\n" << RESET;
    }
  } while (opcion != 3);  // Salir si elige la opción 3

  return 0;
}
