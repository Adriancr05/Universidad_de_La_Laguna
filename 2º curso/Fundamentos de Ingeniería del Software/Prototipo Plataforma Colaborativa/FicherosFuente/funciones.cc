// Inclusión de cabeceras necesarias
#include "../FicherosDeCabecera/funciones.h"
#include "../FicherosDeCabecera/seccion_documentos.h"
#include "../FicherosDeCabecera/tareas.h"
#include "../FicherosDeCabecera/seccion_espacios_de_trabajo.h"
#include "../FicherosDeCabecera/configuracion_perfil.h"

// Comprueba si un correo termina con el dominio válido
bool CorreoValido(const std::string& correo) {
  return correo.size() > DOMINIO.size() && correo.substr(correo.size() - DOMINIO.size()) == DOMINIO;
}

// Permite al usuario iniciar sesión comprobando sus credenciales
bool IniciarSesion(std::shared_ptr<Usuario>& usuario) {
  std::string correo, password;
  bool encontrado = false;
  LimpiarPantalla();
  std::cout << BLUE << "\n--- Iniciar Sesión ---\n";
  std::cout << "Correo: " << RESET;
  std::cin >> correo;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpiar el buffer
  OcultarPasswd(password); // Solicita contraseña de forma oculta

  // Lectura del archivo de base de datos para verificar credenciales
  std::ifstream archivo(BASE_DE_DATOS);
  std::string linea;
  while (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    std::string nombre, apellido, nombre_usuario, telefono, correo_guardado, password_guardada, rol;
    std::getline(ss, nombre, '|');
    std::getline(ss, apellido, '|');
    std::getline(ss, nombre_usuario, '|');
    std::getline(ss, telefono, '|');
    std::getline(ss, correo_guardado, '|');
    std::getline(ss, password_guardada, '|');
    std::getline(ss, rol, '|');

    // Verifica si las credenciales coinciden
    if (correo == correo_guardado && password == password_guardada) {
      LimpiarPantalla();
      std::cout << GREEN << "✅ Sesión iniciada correctamente. ¡Bienvenido, " << nombre << "!\n" << RESET;
      usuario = std::make_shared<Usuario>(nombre, apellido, nombre_usuario, telefono, correo, password, rol);
      encontrado = true;
      break;
    }
  }

  if (!encontrado) {
    std::cout << RED << "❌ Correo o contraseña incorrectos.\n" << RESET;
  }
  return encontrado;
}

// Permite crear una nueva cuenta de usuario y guardarla en el archivo
void CrearCuenta() {
  std::string nombre, apellido, usuario, telefono, correo, password, rol;
  LimpiarPantalla();
  std::cout << BLUE << "\n--- Crear Cuenta ---\n";
  std::cout << "Nombre: " << RESET;
  std::cin >> nombre;
  std::cout << BLUE << "Apellido: " << RESET;
  std::cin >> apellido;
  std::cout << BLUE << "Nombre de usuario (recomendado nombre_apellido): " << RESET;
  std::cin >> usuario;
  std::cout << BLUE << "Teléfono: " << RESET;
  std::cin >> telefono;
  std::cout << BLUE << "Rol del usuario (LECTOR, EDITOR, MODERADOR, ADMIN): " << RESET;
  std::cin >> rol;

  // Validación del correo
  do {
      std::cout << BLUE << "Correo (debe terminar en " << DOMINIO << "): " << RESET;
      std::cin >> correo;
      if (!CorreoValido(correo)) {
          std::cout << RED << "❌ Correo inválido. Intente de nuevo.\n" << RESET;
      }
  } while (!CorreoValido(correo));

  // Comprobación de existencia previa del usuario o correo
  if (ComprobarExistencia(usuario, correo)) {
    std::cout << RED << "❌ El nombre de usuario o correo ya están en uso. Intente con otro.\n" << RESET;
    return;
  }

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  OcultarPasswd(password); // Solicita la contraseña sin mostrarla

  // Guardar el nuevo usuario en la base de datos
  std::ofstream archivo(BASE_DE_DATOS, std::ios::app);
  archivo << nombre << "|" << apellido << "|" << usuario << "|" << telefono << "|" << correo << "|" << password << "|" << rol << "\n";
  LimpiarPantalla();
  std::cout << GREEN << "✅ Cuenta creada exitosamente.\n" << RESET;
}

// Verifica si ya existe el nombre de usuario o correo
bool ComprobarExistencia(const std::string& usuario, const std::string& correo) {
  std::ifstream archivo(BASE_DE_DATOS);
  std::string linea;
  while (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    std::string nombre, apellido, nombre_usuario, telefono, correo_guardado, password_guardada, rol;
    std::getline(ss, nombre, '|');
    std::getline(ss, apellido, '|');
    std::getline(ss, nombre_usuario, '|');
    std::getline(ss, telefono, '|');
    std::getline(ss, correo_guardado, '|');
    std::getline(ss, password_guardada, '|');
    std::getline(ss, rol, '|');
    if (usuario == nombre_usuario || correo == correo_guardado) {
      return true;
    }
  }
  return false;
}

// Muestra la lista de contactos excluyendo al usuario actual
void ImprimirListaDeContactos(const std::string& nombre) {
  std::cout << MAGENTA << "\n--- 👤 Lista de contactos ---\n" << RESET;
  std::ifstream archivo(BASE_DE_DATOS);
  std::string linea;
  while (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    std::string nombre_contacto, apellido, nombre_usuario, telefono, correo_guardado, password_guardada;
    std::getline(ss, nombre_contacto, '|');
    std::getline(ss, apellido, '|');
    std::getline(ss, nombre_usuario, '|');
    std::getline(ss, telefono, '|');
    std::getline(ss, correo_guardado, '|');
    std::getline(ss, password_guardada, '|');
    if (nombre != nombre_usuario) {
      std::cout << "- " << nombre_contacto << '\n';
    }
  }
}

// Muestra el menú principal tras iniciar sesión
void MenuInicioSesion(std::shared_ptr<Usuario>& usuario) {
  int opcion;
  do {
    std::cout << "\n===== MENÚ DE USUARIO (" << usuario->GetNombreUsuario() << ") =====\n";
    std::cout << "0. Cerrar sesión\n";
    std::cout << "1. Ver perfil\n";
    std::cout << "2. Documentos\n";
    std::cout << "3. Configuración de Perfil\n";
    std::cout << "4. Espacios de Trabajo\n";
    std::cout << "5. Ver lista de contactos\n";
    std::cout << "6. Tareas\n";

    // Opción exclusiva para administradores
    if (usuario->GetRol() == "ADMIN") {
      std::cout << "7. Gestionar roles de usuarios\n";
      std::cout << "8. Supervisar actividad de equipos\n";
    }

    std::cout << "Seleccione una opción: ";
    std::cin >> opcion;

    switch (opcion) {
      case 0:
        LimpiarPantalla();
        std::cout << ORANGE << "👋 Sesión cerrada. Volviendo al menú principal...\n" << RESET;
        sleep(2);
        break;
      case 1:
        LimpiarPantalla();
        std::cout << MAGENTA << "\n--- Perfil de " << usuario->GetNombre() << " ---\n";
        std::cout << "Nombre: " << RESET << usuario->GetNombre() << "\n";
        std::cout << MAGENTA << "Apellido: " << RESET << usuario->GetApellido() << "\n";
        std::cout << MAGENTA << "Nombre de Usuario: " << RESET << usuario->GetNombreUsuario() << "\n";
        std::cout << MAGENTA << "Teléfono: " << RESET << usuario->GetTelefono() << "\n";
        std::cout << MAGENTA << "Correo Electrónico: " << RESET << usuario->GetCorreo() << "\n";
        break;
      case 2:
        LimpiarPantalla();
        MenuDocumentos(usuario);
        break;
      case 3:
        LimpiarPantalla();
        MenuConfiguracionPerfil(usuario);
        break;
      case 4:
        LimpiarPantalla();
        MenuEspaciosDeTrabajo(usuario);
        break;
      case 5:
        LimpiarPantalla();
        ImprimirListaDeContactos(usuario->GetNombreUsuario());
        break;
      case 6:
        LimpiarPantalla();
        MenuTareas(usuario);
        break;
      case 7:
        LimpiarPantalla();
        GestionarRoles();
        break;
      case 8:
        LimpiarPantalla();
        MostrarActividadEquipos(usuario->GetNombreUsuario(), usuario->GetRol());
        break;
      default:
        std::cout << RED << "❌ Opción no válida.\n" << RESET;
    }
  } while (opcion != 0);
}

// Solicita una contraseña de forma oculta (modo consola segura)
void OcultarPasswd(std::string& password) {
  struct termios oldt, newt;
  char ch;

  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ECHO | ICANON);  // Desactiva eco y modo canónico
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  std::cout << BLUE << "Contraseña: " << RESET;
  while (true) {
    ch = getchar();
    if (ch == '\n') break;
    if (ch == 127 || ch == 8) {
        if (!password.empty()) {
            password.pop_back();
            std::cout << "\b \b";
        }
    } else {
        password += ch;
        std::cout << "●";
    }
  }

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  std::cout << std::endl;
}

// Panel de administración para cambiar roles
void mostrarMenuAdmin(std::vector<Usuario>& usuarios) {
  std::cout << "=== Panel de Administración ===\n";
  for (size_t i = 0; i < usuarios.size(); ++i) {
      std::cout << i << ". " << usuarios[i].GetNombre() << "\n";
  }

  int indice;
  std::cout << "Seleccione usuario a modificar: ";
  std::cin >> indice;

  std::cout << "\n0: LECTOR\n1: EDITOR\n2: MODERADOR\n3: ADMIN\nSeleccione nuevo rol:";
  int nuevoRol;
  std::cin >> nuevoRol;

  usuarios[indice].SetRol(static_cast<Rol>(nuevoRol));
  std::cout << "Rol actualizado correctamente.\n";
}

// Conversión entre enum Rol y string
std::string RolToString(Rol rol) {
  switch (rol) {
      case Rol::LECTOR: return "LECTOR";
      case Rol::EDITOR: return "EDITOR";
      case Rol::MODERADOR: return "MODERADOR";
      case Rol::ADMIN: return "ADMIN";
      default: return "DESCONOCIDO";
  }
}

Rol StringToRol(const std::string& rolStr) {
  if (rolStr == "LECTOR") return Rol::LECTOR;
  if (rolStr == "EDITOR") return Rol::EDITOR;
  if (rolStr == "MODERADOR") return Rol::MODERADOR;
  if (rolStr == "ADMIN") return Rol::ADMIN;
  throw std::invalid_argument("Rol no válido: " + rolStr);
}

// Carga todos los usuarios desde el archivo
std::vector<Usuario> CargarUsuariosDesdeArchivo(const std::string& archivo) {
  std::ifstream entrada(archivo);
  std::vector<Usuario> usuarios;
  std::string linea;
  while (std::getline(entrada, linea)) {
      std::istringstream iss(linea);
      std::string nombre, apellido, usuario, telefono, correo, contraseña, rolStr;
      std::getline(iss, nombre, '|');
      std::getline(iss, apellido, '|');
      std::getline(iss, usuario, '|');
      std::getline(iss, telefono, '|');
      std::getline(iss, correo, '|');
      std::getline(iss, contraseña, '|');
      std::getline(iss, rolStr);
      usuarios.emplace_back(nombre, apellido, usuario, telefono, correo, contraseña, rolStr);
  }
  return usuarios;
}

// Guarda todos los usuarios en el archivo sobrescribiendo el contenido
void GuardarUsuariosEnArchivo(const std::vector<Usuario>& usuarios, const std::string& archivo) {
  std::ofstream salida(archivo, std::ios::trunc);
  for (const auto& u : usuarios) {
      salida << u.GetNombre() << "|"
             << u.GetApellido() << "|"
             << u.GetNombreUsuario() << "|"
             << u.GetTelefono() << "|"
             << u.GetCorreo() << "|"
             << u.GetContraseña() << "|"
             << u.GetRol() << "\n";
  }
}

// Lógica principal para gestión de roles desde el menú
void GestionarRoles() {
  auto usuarios = CargarUsuariosDesdeArchivo(BASE_DE_DATOS);
  std::cout << CYAN << "=== Gestión de roles ===\n" << RESET;
  for (size_t i = 0; i < usuarios.size(); ++i) {
      std::cout << i << ". " << usuarios[i].GetNombreUsuario()
                << " (" << usuarios[i].GetRol() << ")\n";
  }

  std::cout << "\nSeleccione el usuario a modificar: ";
  int indice;
  std::cin >> indice;

  std::cout << "\n0. LECTOR\n1. EDITOR\n2. MODERADOR\n3. ADMIN\n";
  std::cout << "Seleccione el nuevo rol: ";
  int nuevoRol;
  std::cin >> nuevoRol;

  usuarios[indice].SetRol(static_cast<Rol>(nuevoRol));
  GuardarUsuariosEnArchivo(usuarios, BASE_DE_DATOS);

  std::cout << GREEN << "✅ Rol actualizado correctamente.\n" << RESET;
}

// Supervisar actividad de equipos
void MostrarActividadEquipos(const std::string& usuario_actual, const std::string& rol_usuario) {
  LimpiarPantalla();

  if (rol_usuario != "ADMIN") {
    std::cout << RED << "❌ Acceso denegado. Solo administradores pueden ver la actividad de los equipos.\n" << RESET;
    return;
  }

  std::ifstream archivo("OtrosFicheros/historial_actividad.txt");
  if (!archivo) {
    std::cout << RED << "❌ No se pudo acceder al historial de actividad.\n" << RESET;
    return;
  }

  std::string linea;
  bool hay_actividad = false;
  std::cout << CYAN << "📊 Historial de actividad reciente de los equipos:\n\n" << RESET;

  while (std::getline(archivo, linea)) {
    if (!linea.empty()) {
      std::cout << "- " << linea << "\n";
      hay_actividad = true;
    }
  }

  if (!hay_actividad) {
    std::cout << ORANGE << "⚠️ No hay actividad reciente registrada.\n" << RESET;
  }
}

// Calendario
bool FechaValida(const std::string& fecha) {
  if (fecha.size() != 10 || fecha[2] != '/' || fecha[5] != '/') return false;
  std::string dia_str = fecha.substr(0, 2);
  std::string mes_str = fecha.substr(3, 2);
  std::string anio_str = fecha.substr(6, 4);

  int dia, mes, anio;
  try {
    dia = std::stoi(dia_str);
    mes = std::stoi(mes_str);
    anio = std::stoi(anio_str);
  } catch (...) {
    return false;
  }

  if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || anio < 1900 || anio > 2100) return false;

  return true;
}