#include "../FicherosDeCabecera/seccion_espacios_de_trabajo.h" // Cabecera específica de esta sección
#include "../FicherosDeCabecera/funciones.h"                    // Funciones generales utilizadas en el sistema

// Función principal del menú para gestionar espacios de trabajo
void MenuEspaciosDeTrabajo(std::shared_ptr<Usuario> usuario) {
  int opcion;
  std::string nombre_usuario = usuario->GetNombreUsuario(); // Se obtiene el nombre del usuario logueado

  do {
    LimpiarPantalla(); // Limpia la pantalla de la consola
    std::cout << CYAN << "--- SECCIÓN DE ESPACIOS DE TRABAJO ---\n" << RESET;
    std::cout << "0. Volver al menú principal\n";
    std::cout << "1. Crear nuevo espacio de trabajo\n";
    std::cout << "2. Ver lista de espacios de trabajo\n";
    std::cout << "3. Ver un espacio de trabajo\n";
    std::cout << "4. Cambiar nombre de un espacio de trabajo\n";
    std::cout << "5. Cambiar descripción de un espacio de trabajo\n";
    std::cout << "6. Añadir usuarios a un espacio de trabajo\n";
    std::cout << "7. Eliminar usuarios de un espacio de trabajo\n";
    std::cout << "8. Eliminar espacio de trabajo\n";
    std::cout << GRIS << "Seleccione una opción: " << RESET;
    std::cin >> opcion;

    // Se ejecuta la opción seleccionada por el usuario
    switch (opcion) {
      case 0: break; // Salir al menú principal
      case 1: CrearEspacioDeTrabajo(nombre_usuario); break;
      case 2: VerEspaciosDeTrabajo(nombre_usuario); break;
      case 3: VerDetallesEspacioDeTrabajo(nombre_usuario); break;
      case 4: ModificarNombre(nombre_usuario); break;
      case 5: ModificarDescripcion(nombre_usuario); break;
      case 6: AñadirUsuarios(nombre_usuario); break;
      case 7: EliminarUsuarios(nombre_usuario); break;
      case 8: EliminarEspacioDeTrabajo(nombre_usuario); break;
      default: std::cout << RED << "❌ Opción inválida.\n" << RESET;
    }

    // Espera al usuario antes de continuar, si no eligió salir
    if (opcion != 0) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << GRIS << "\nPresione Enter para continuar...";
      std::cin.get();
    }

  } while (opcion != 0); // Repite hasta que el usuario elija salir
}


void CrearEspacioDeTrabajo(const std::string& usuario) {
  std::string nombre, descripcion;
  int size;

  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo (sin espacios): " << RESET;
  std::getline(std::cin, nombre);

  std::cout << BLUE << "Descripción del espacio de trabajo: " << RESET;
  std::getline(std::cin, descripcion);

  // Crea la carpeta para el nuevo espacio de trabajo
  std::string ruta = "EspaciosDeTrabajo/" + usuario + "_" + nombre;
  std::string comando = "mkdir " + ruta;
  system(comando.c_str());

  // Archivos para guardar descripción y usuarios
  std::ofstream archivo_descripcion(ruta + "/descripcion.txt");
  std::ofstream archivo_usuarios(ruta + "/usuarios.txt");

  if (!archivo_descripcion || !archivo_usuarios) {
    std::cout << RED << "❌ Error al crear el espacio de trabajo.\n" << RESET;
    return;
  }

  archivo_descripcion << descripcion;
  archivo_descripcion.close();

  std::cout << BLUE << "Número de usuarios a añadir: " << RESET;
  std::cin >> size;
  std::cout << BLUE << "Usuarios a añadir (separados por espacios): " << RESET;
  
  for (int i = 0; i < size; i++) {
    std::string tmp;
    std::cin >> tmp;
    archivo_usuarios << tmp << std::endl;
  }

  archivo_usuarios.close();

  std::cout << GREEN << "✅ Espacio de trabajo \"" << nombre << "\" creado correctamente.\n" << RESET;
}


void VerEspaciosDeTrabajo(const std::string& usuario) {
  std::string comando = "ls EspaciosDeTrabajo"; // Comando para listar los directorios
  std::cout << CYAN << "\n🏢 Espacios de Trabajo:\n" << RESET;
  system(comando.c_str()); // Muestra el contenido de la carpeta
}

void VerDetallesEspacioDeTrabajo(const std::string& usuario) {
  std::string nombre;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo: " << RESET;
  std::getline(std::cin, nombre);

  std::string ruta = "EspaciosDeTrabajo/" + usuario + "_" + nombre;
  std::ifstream archivo_descripcion(ruta + "/descripcion.txt");
  std::ifstream archivo_usuarios(ruta + "/usuarios.txt");

  if (!archivo_descripcion || !archivo_usuarios) {
    std::cout << RED << "❌ Espacio de trabajo no encontrado.\n" << RESET;
    return;
  }

  std::cout << CYAN << "\n📑 Detalles del espacio de trabajo:\n" << RESET;

  std::cout << ORANGE << "Descripción del espacio de trabajo:\n" << RESET;
  std::string linea;
  while (std::getline(archivo_descripcion, linea)) {
    std::cout << linea << "\n";
  }
  archivo_descripcion.close();

  std::cout << ORANGE << "Usuarios miembros del espacio de trabajo:\n" << RESET;
  while (std::getline(archivo_usuarios, linea)) {
    std::cout << linea << "\n";
  }
  archivo_usuarios.close();
}

void ModificarNombre(const std::string& usuario) {
  std::string nombre_actual, nuevo_nombre;
  std::cin.ignore();
  std::cout << BLUE << "Nombre actual del espacio de trabajo (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nombre_actual);

  std::string ruta_actual = "EspaciosDeTrabajo/" + usuario + "_" + nombre_actual;

  // Verifica que exista
  if (!std::filesystem::exists(ruta_actual) || !std::filesystem::is_directory(ruta_actual)) {
    std::cout << RED << "❌ Espacio de trabajo no encontrado.\n" << RESET;
    return;
  }

  std::cout << BLUE << "Nuevo nombre para el espacio de trabajo (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nuevo_nombre);
  std::string ruta_nueva = "EspaciosDeTrabajo/" + usuario + "_" + nuevo_nombre;

  if (std::filesystem::exists(ruta_nueva)) {
    std::cout << RED << "❌ Ya existe un espacio de trabajo con ese nombre.\n" << RESET;
    return;
  }

  try {
    std::filesystem::rename(ruta_actual, ruta_nueva);
    std::cout << GREEN << "✅ Nombre del espacio de trabajo cambiado correctamente.\n" << RESET;
  } catch (const std::filesystem::filesystem_error& e) {
    std::cout << RED << "❌ Error al renombrar el espacio de trabajo: " << e.what() << "\n" << RESET;
  }
}


void ModificarDescripcion(const std::string& usuario) {
  std::string nombre_espacio, nueva_descripcion;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nombre_espacio);

  std::string ruta = "EspaciosDeTrabajo/" + usuario + "_" + nombre_espacio + "/descripcion.txt";

  if (!std::filesystem::exists(ruta)) {
    std::cout << RED << "❌ Espacio de trabajo no encontrado.\n" << RESET;
    return;
  }

  std::cout << BLUE << "Nueva descripción: " << RESET;
  std::getline(std::cin, nueva_descripcion);

  std::ofstream archivo_descripcion(ruta);
  if (!archivo_descripcion) {
    std::cout << RED << "❌ Error al modificar la descripción.\n" << RESET;
    return;
  }

  archivo_descripcion << nueva_descripcion;
  std::cout << GREEN << "✅ Descripción actualizada correctamente.\n" << RESET;
}

void AñadirUsuarios(const std::string& usuario) {
  std::string nombre_espacio;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nombre_espacio);

  std::string ruta_usuarios = "EspaciosDeTrabajo/" + usuario + "_" + nombre_espacio + "/usuarios.txt";

  if (!std::filesystem::exists(ruta_usuarios)) {
    std::cout << RED << "❌ Espacio de trabajo no encontrado.\n" << RESET;
    return;
  }

  std::vector<std::string> usuarios;
  std::ifstream archivo_entrada(ruta_usuarios);
  std::string linea;
  while (std::getline(archivo_entrada, linea)) {
    usuarios.push_back(linea);
  }
  archivo_entrada.close();

  int cantidad;
  std::cout << BLUE << "Número de usuarios a añadir: " << RESET;
  std::cin >> cantidad;
  std::cout << BLUE << "Nombres de usuario a añadir (separados por espacios): " << RESET;

  for (int i = 0; i < cantidad; i++) {
    std::string nuevo_usuario;
    std::cin >> nuevo_usuario;

    // Solo añadir si no existe
    if (std::find(usuarios.begin(), usuarios.end(), nuevo_usuario) == usuarios.end()) {
      usuarios.push_back(nuevo_usuario);
    } else {
      std::cout << ORANGE << "⚠️ El usuario " << nuevo_usuario << " ya está en el espacio.\n" << RESET;
    }
  }

  std::ofstream archivo_salida(ruta_usuarios);
  for (const auto& user : usuarios) {
    archivo_salida << user << "\n";
  }

  std::cout << GREEN << "✅ Usuarios añadidos correctamente.\n" << RESET;
}

void EliminarUsuarios(const std::string& usuario) {
  std::string nombre_espacio;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nombre_espacio);

  std::string ruta_usuarios = "EspaciosDeTrabajo/" + usuario + "_" + nombre_espacio + "/usuarios.txt";

  if (!std::filesystem::exists(ruta_usuarios)) {
    std::cout << RED << "❌ Espacio de trabajo no encontrado.\n" << RESET;
    return;
  }

  std::vector<std::string> usuarios;
  std::ifstream archivo_entrada(ruta_usuarios);
  std::string linea;
  while (std::getline(archivo_entrada, linea)) {
    usuarios.push_back(linea);
  }
  archivo_entrada.close();

  std::cout << CYAN << "\nUsuarios actuales en el espacio:\n" << RESET;
  for (const auto& user : usuarios) {
    std::cout << "- " << user << "\n";
  }

  int cantidad;
  std::cout << BLUE << "\nNúmero de usuarios a eliminar: " << RESET;
  std::cin >> cantidad;
  std::cout << BLUE << "Nombres de usuario a eliminar (separados por espacios): " << RESET;

  for (int i = 0; i < cantidad; i++) {
    std::string usuario_a_eliminar;
    std::cin >> usuario_a_eliminar;

    auto it = std::find(usuarios.begin(), usuarios.end(), usuario_a_eliminar);
    if (it != usuarios.end()) {
      usuarios.erase(it);
      std::cout << GREEN << "✅ Usuario " << usuario_a_eliminar << " eliminado.\n" << RESET;
    } else {
      std::cout << RED << "❌ El usuario " << usuario_a_eliminar << " no está en el espacio.\n" << RESET;
    }
  }

  std::ofstream archivo_salida(ruta_usuarios);
  for (const auto& user : usuarios) {
    archivo_salida << user << "\n";
  }
}

void EliminarEspacioDeTrabajo(const std::string& usuario) {
  std::string nombre;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del espacio de trabajo que deseas eliminar (sin el usuario inicial): " << RESET;
  std::getline(std::cin, nombre);

  std::string comando = "rm -rf EspaciosDeTrabajo/" + usuario + "_" + nombre;
  system(comando.c_str()); // Elimina completamente el directorio

  std::cout << GREEN << "✅ Espacio de trabajo eliminado correctamente.\n" << RESET;
}