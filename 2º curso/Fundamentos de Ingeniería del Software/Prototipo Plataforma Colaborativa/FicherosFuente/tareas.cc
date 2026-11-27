#include "../FicherosDeCabecera/tareas.h"     // Inclusión del archivo de cabecera de tareas
#include "../FicherosDeCabecera/funciones.h"  // Inclusión de funciones auxiliares

// Menú principal para gestionar tareas
void MenuTareas(std::shared_ptr<Usuario> usuario) {
  int opcion;
  std::string nombre_usuario = usuario->GetNombreUsuario();  // Obtener el nombre del usuario actual

  do {
    LimpiarPantalla();  // Limpiar la pantalla antes de mostrar el menú
    std::cout << CYAN << "--- SECCIÓN DE TAREAS ---\n" << RESET;
    std::cout << "0. Volver al menú principal\n";
    std::cout << "1. Crear nueva tarea\n";
    std::cout << "2. Ver lista de tareas\n";
    std::cout << "3. Ver tarea específica\n";
    std::cout << "4. Eliminar tarea\n";
    std::cout << GRIS << "Seleccione una opción: " << RESET;
    std::cin >> opcion;

    // Ejecutar función correspondiente según la opción seleccionada
    switch (opcion) {
      case 0: break;  // Salir al menú principal
      case 1: CrearTarea(nombre_usuario); break;
      case 2: VerListaTareas(nombre_usuario); break;
      case 3: VerTareaEspecifica(nombre_usuario); break;
      case 4: EliminarTarea(nombre_usuario); break;
      default: std::cout << RED << "❌ Opción inválida.\n" << RESET;
    }

    // Esperar al usuario antes de continuar si no se eligió salir
    if (opcion != 0) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << GRIS << "\nPresione Enter para continuar...";
      std::cin.get();
    }

  } while (opcion != 0);  // Repetir mientras no se seleccione salir
}

// Función para crear una nueva tarea
void CrearTarea(const std::string& usuario_actual) {
  Tarea nueva_tarea;
  std::cin.ignore();  // Limpiar buffer

  std::cout << BLUE << "Nombre de la tarea (sin espacios): " << RESET;
  std::getline(std::cin, nueva_tarea.nombre);

  std::cout << BLUE << "Descripción de la tarea: " << RESET;
  std::getline(std::cin, nueva_tarea.descripcion);

  do {
    std::cout << BLUE << "Fecha límite (DD/MM/AAAA): " << RESET;
    std::getline(std::cin, nueva_tarea.fecha_limite);

    if (nueva_tarea.fecha_limite.empty()) {
      std::cout << RED << "❌ La fecha no puede estar vacía.\n" << RESET;
    } else if (!FechaValida(nueva_tarea.fecha_limite)) {
      std::cout << RED << "❌ Formato incorrecto. Usa DD/MM/AAAA.\n" << RESET;
    } else {
      break;
    }
  } while (true);

  int cantidad;
  do {
    std::cout << BLUE << "Número de usuarios destinatarios: " << RESET;
    std::cin >> cantidad;
    std::cin.ignore();

    if (cantidad <= 0) {
      std::cout << RED << "❌ Debes asignar al menos un destinatario.\n" << RESET;
    } else if (cantidad > 10) {
      std::cout << ORANGE << "⚠️ Has seleccionado más de 10 usuarios. ¿Deseas continuar? (s/n): " << RESET;
      char confirmacion;
      std::cin >> confirmacion;
      std::cin.ignore();
      if (confirmacion != 's' && confirmacion != 'S') {
        std::cout << RED << "❌ Cancelando creación de tarea.\n" << RESET;
        return;
      } else {
        break;
      }
    } else {
      break;
    }
  } while (true);

  std::cout << BLUE << "Nombres de usuario destinatarios (uno por línea):\n" << RESET;
  for (int i = 0; i < cantidad; i++) {
    std::string destinatario;
    std::getline(std::cin, destinatario);
    nueva_tarea.destinatarios.push_back(destinatario);
  }

  nueva_tarea.creador = usuario_actual;

  auto tareas = CargarTareas();
  tareas.push_back(nueva_tarea);
  GuardarTareas(tareas);

  std::ofstream historial("OtrosFicheros/historial_actividad.txt", std::ios::app);
  time_t now = time(0);
  tm* ltm = localtime(&now);
  historial << std::put_time(ltm, "%d/%m/%Y") << " | " << usuario_actual
            << " | creó tarea '" << nueva_tarea.nombre << "' para "
            << cantidad << " usuario(s)\n";

  std::cout << GREEN << "✅ Tarea \"" << nueva_tarea.nombre << "\" creada correctamente.\n" << RESET;
  std::cout << CYAN << "👥 Destinatarios asignados:\n" << RESET;
  for (const auto& dest : nueva_tarea.destinatarios) {
    std::cout << "- " << dest << "\n";
  }
}


// Muestra todas las tareas asignadas o creadas por el usuario
void VerListaTareas(const std::string& usuario_actual) {
  auto tareas = CargarTareas();

  std::cout << CYAN << "\n📝 Lista de Tareas:\n" << RESET;

  bool tiene_tareas = false;
  for (const auto& tarea : tareas) {
    // Mostrar si el usuario es creador o destinatario
    if (tarea.creador == usuario_actual || EsMiembroDeTarea(tarea, usuario_actual)) {
      tiene_tareas = true;
      std::cout << "- " << tarea.nombre;
      if (tarea.creador == usuario_actual) {
        std::cout << " (Propietario)";
      }
      std::cout << "\n";
    }
  }

  if (!tiene_tareas) {
    std::cout << ORANGE << "No tienes tareas asignadas o creadas.\n" << RESET;
  }
}

// Mostrar detalles de una tarea específica
void VerTareaEspecifica(const std::string& usuario_actual) {
  auto tareas = CargarTareas();
  std::string nombre_tarea;

  std::cin.ignore();
  std::cout << BLUE << "Nombre de la tarea: " << RESET;
  std::getline(std::cin, nombre_tarea);

  for (const auto& tarea : tareas) {
    // Mostrar solo si el usuario es creador o destinatario
    if (tarea.nombre == nombre_tarea &&
        (tarea.creador == usuario_actual || EsMiembroDeTarea(tarea, usuario_actual))) {
      std::cout << CYAN << "\n📑 Detalles de la tarea:\n" << RESET;
      std::cout << ORANGE << "Nombre: " << RESET << tarea.nombre << "\n";
      std::cout << ORANGE << "Creador: " << RESET << tarea.creador << "\n";
      std::cout << ORANGE << "Fecha límite: " << RESET << tarea.fecha_limite << "\n";
      std::cout << ORANGE << "Descripción:\n" << RESET << tarea.descripcion << "\n";
      std::cout << ORANGE << "Destinatarios:\n" << RESET;
      for (const auto& dest : tarea.destinatarios) {
        std::cout << "- " << dest << "\n";
      }
      return;
    }
  }

  std::cout << RED << "❌ Tarea no encontrada o no tienes permisos para verla.\n" << RESET;
}

// Eliminar una tarea si el usuario es el creador
void EliminarTarea(const std::string& usuario_actual) {
  auto tareas = CargarTareas();
  std::string nombre_tarea;

  std::cin.ignore();
  std::cout << BLUE << "Nombre de la tarea a eliminar: " << RESET;
  std::getline(std::cin, nombre_tarea);

  bool eliminada = false;
  for (auto it = tareas.begin(); it != tareas.end(); ++it) {
    if (it->nombre == nombre_tarea && it->creador == usuario_actual) {
      tareas.erase(it);  // Eliminar tarea
      eliminada = true;
      break;
    }
  }

  if (eliminada) {
    GuardarTareas(tareas);
    std::cout << GREEN << "✅ Tarea eliminada correctamente.\n" << RESET;
  } else {
    std::cout << RED << "❌ No se pudo eliminar la tarea (no existe o no eres el creador).\n" << RESET;
  }
}

// Verifica si un usuario está en la lista de destinatarios de una tarea
bool EsMiembroDeTarea(const Tarea& tarea, const std::string& usuario) {
  return std::find(tarea.destinatarios.begin(), tarea.destinatarios.end(), usuario) != tarea.destinatarios.end();
}

// Carga las tareas desde el archivo
std::vector<Tarea> CargarTareas() {
  std::vector<Tarea> tareas;
  std::ifstream archivo("Tareas/tareas.txt");

  if (!archivo) return tareas;  // Si el archivo no existe, retornar lista vacía

  std::string linea;
  while (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    Tarea t;
    std::getline(ss, t.nombre, '|');
    std::getline(ss, t.creador, '|');
    std::getline(ss, t.fecha_limite, '|');
    std::getline(ss, t.descripcion, '|');

    std::string dests;
    std::getline(ss, dests, '|');
    std::stringstream ss_dests(dests);
    std::string dest;
    while (std::getline(ss_dests, dest, ',')) {
      if (!dest.empty()) t.destinatarios.push_back(dest);
    }

    tareas.push_back(t);
  }

  return tareas;
}

// Guarda las tareas en el archivo
void GuardarTareas(const std::vector<Tarea>& tareas) {
  std::ofstream archivo("Tareas/tareas.txt");

  for (const auto& t : tareas) {
    archivo << t.nombre << "|" << t.creador << "|" << t.fecha_limite << "|" << t.descripcion << "|";

    for (size_t i = 0; i < t.destinatarios.size(); ++i) {
      archivo << t.destinatarios[i];
      if (i != t.destinatarios.size() - 1) archivo << ",";  // Separar con comas
    }

    archivo << "\n";  // Nueva línea para siguiente tarea
  }
}
