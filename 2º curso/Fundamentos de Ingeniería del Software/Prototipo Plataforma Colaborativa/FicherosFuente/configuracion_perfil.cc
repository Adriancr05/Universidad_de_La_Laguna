#include "../FicherosDeCabecera/configuracion_perfil.h"
#include "../comun.h"

// Menú principal para la configuración del perfil de usuario
void MenuConfiguracionPerfil(std::shared_ptr<Usuario>& usuario) {
  int opcion;
  do {
    std::cout << CYAN << "\n--- Configuración de Perfil ---\n" << RESET;
    std::cout << "1. Cambiar contraseña\n";
    std::cout << "2. Cambiar nombre de usuario\n";
    std::cout << "3. Cambiar correo electrónico\n";
    std::cout << "4. Volver al menú\n";
    std::cout << "Seleccione una opción: ";
    std::cin >> opcion;
    std::cin.ignore();  // Limpiar el buffer

    switch (opcion) {
      case 1:
        CambiarContraseña(usuario);
        break;
      case 2:
        CambiarNombreUsuario(usuario);
        break;
      case 3:
        CambiarCorreo(usuario);
        break;
      case 4:
        return;  // Salir del menú
      default:
        std::cout << RED << "❌ Opción no válida.\n" << RESET;
    }
  } while (opcion != 4);
}

// Permite cambiar la contraseña del usuario actual
void CambiarContraseña(std::shared_ptr<Usuario>& usuario) {
  std::string nueva_contraseña;
  std::cout << "Nueva contraseña: ";
  std::getline(std::cin, nueva_contraseña);

  // Crear un nuevo objeto con la contraseña actualizada
  Usuario modificado = Usuario(usuario->GetNombre(), usuario->GetApellido(), usuario->GetNombreUsuario(),
                               usuario->GetTelefono(), usuario->GetCorreo(), nueva_contraseña, usuario->GetRol());

  GuardarCambios(*usuario, modificado);
  usuario = std::make_shared<Usuario>(modificado);  // Actualizar puntero
  std::cout << GREEN << "✅ Contraseña actualizada.\n" << RESET;
}

// Permite cambiar el nombre de usuario
void CambiarNombreUsuario(std::shared_ptr<Usuario>& usuario) {
  std::string nuevo_usuario;
  std::cout << "Nuevo nombre de usuario: ";
  std::getline(std::cin, nuevo_usuario);

  Usuario modificado = Usuario(usuario->GetNombre(), usuario->GetApellido(), nuevo_usuario,
                               usuario->GetTelefono(), usuario->GetCorreo(), usuario->GetContraseña(), usuario->GetRol());

  GuardarCambios(*usuario, modificado);
  usuario = std::make_shared<Usuario>(modificado);
  std::cout << GREEN << "✅ Nombre de usuario actualizado.\n" << RESET;
}

// Permite cambiar el correo electrónico, validando que termine con el dominio permitido
void CambiarCorreo(std::shared_ptr<Usuario>& usuario) {
  std::string nuevo_correo;
  do {
    std::cout << "Nuevo correo electrónico (debe terminar en " << DOMINIO << "): ";
    std::getline(std::cin, nuevo_correo);

    // Validar que el nuevo correo termine con el dominio esperado
    if (nuevo_correo.size() < DOMINIO.size() || nuevo_correo.substr(nuevo_correo.size() - DOMINIO.size()) != DOMINIO) {
      std::cout << RED << "❌ Correo inválido. Intente de nuevo.\n" << RESET;
    }
  } while (nuevo_correo.size() < DOMINIO.size() || nuevo_correo.substr(nuevo_correo.size() - DOMINIO.size()) != DOMINIO);
  
  Usuario modificado = Usuario(usuario->GetNombre(), usuario->GetApellido(), usuario->GetNombreUsuario(),
                               usuario->GetTelefono(), nuevo_correo, usuario->GetContraseña(), usuario->GetRol());

  GuardarCambios(*usuario, modificado);
  usuario = std::make_shared<Usuario>(modificado);
  std::cout << GREEN << "✅ Correo electrónico actualizado.\n" << RESET;
}

// Reemplaza los datos del usuario original con los del modificado en el archivo base de datos
void GuardarCambios(const Usuario& original, const Usuario& modificado) {
  std::ifstream archivo_entrada(BASE_DE_DATOS);  // Abrir archivo de entrada
  std::ofstream archivo_temp("temp.txt");        // Archivo temporal para guardar cambios
  std::string linea;

  // Leer línea por línea del archivo
  while (std::getline(archivo_entrada, linea)) {
    std::stringstream ss(linea);
    std::string nombre, apellido, nombre_usuario, telefono, correo, contraseña;

    // Extraer campos separados por '|'
    std::getline(ss, nombre, '|');
    std::getline(ss, apellido, '|');
    std::getline(ss, nombre_usuario, '|');
    std::getline(ss, telefono, '|');
    std::getline(ss, correo, '|');
    std::getline(ss, contraseña, '|');

    // Si es el usuario a modificar, escribir los nuevos datos
    if (correo == original.GetCorreo()) {
      archivo_temp << modificado.GetNombre() << "|"
                   << modificado.GetApellido() << "|"
                   << modificado.GetNombreUsuario() << "|"
                   << modificado.GetTelefono() << "|"
                   << modificado.GetCorreo() << "|"
                   << modificado.GetContraseña() << "\n";
    } else {
      // Escribir los datos originales si no coincide
      archivo_temp << nombre << "|" << apellido << "|" << nombre_usuario << "|"
                   << telefono << "|" << correo << "|" << contraseña << "\n";
    }
  }

  // Reemplazar archivo original por el temporal
  archivo_entrada.close();
  archivo_temp.close();
  std::remove(BASE_DE_DATOS.c_str());
  std::rename("temp.txt", BASE_DE_DATOS.c_str());
}
