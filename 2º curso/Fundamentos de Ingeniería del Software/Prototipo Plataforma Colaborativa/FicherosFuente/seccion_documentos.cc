#include "../FicherosDeCabecera/seccion_documentos.h" // Incluye la cabecera específica de la sección de documentos
#include "../FicherosDeCabecera/funciones.h"          // Incluye funciones generales del sistema

// Función para crear un nuevo documento de texto para el usuario actual
void CrearDocumento(const std::string& usuario) {
  std::string nombre_doc, contenido;

  // Ignora cualquier carácter pendiente en el buffer de entrada
  std::cin.ignore();

  // Solicita al usuario el nombre del documento (sin espacios)
  std::cout << BLUE << "Nombre del documento (sin espacios): " << RESET;
  std::getline(std::cin, nombre_doc);

  // Solicita el contenido del documento
  std::cout << BLUE << "Contenido del documento:\n" << RESET;
  std::getline(std::cin, contenido);

  // Construye la ruta del archivo, concatenando el usuario con el nombre del documento
  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";

  // Crea y abre el archivo para escritura
  std::ofstream archivo(ruta);
  if (!archivo) {
    std::cout << RED << "❌ Error al crear el documento.\n" << RESET;
    return;
  }

  // Escribe el contenido en el archivo
  archivo << contenido;

  // Mensaje de éxito
  std::cout << GREEN << "✅ Documento \"" << nombre_doc << "\" creado correctamente.\n" << RESET;
}

void VerDocumentos(const std::string& usuario, bool mostrar_enter) {
  std::string comando = "ls Documentos | grep '^" + usuario + "_'";
  std::cout << CYAN << "\n📄 Tus documentos:\n" << RESET;
  system(comando.c_str());
  if (mostrar_enter) {
    std::cout << GRIS << "\nPresione Enter para continuar..." << RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // limpia buffer
    std::cin.get();
  }
}

void LeerDocumento(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del documento a leer (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::ifstream archivo(ruta);
  if (!archivo) {
    std::cout << RED << "❌ Documento no encontrado.\n" << RESET;
    return;
  }

  std::cout << CYAN << "\nContenido del documento:\n" << RESET;
  std::string linea;
  while (std::getline(archivo, linea)) {
    std::cout << linea << "\n";
  }
}

void GuardarEnHistorial(const std::string& usuario, const std::string& nombre_doc) {
  std::string ruta_original = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::ifstream original(ruta_original);
  if (!original) return;

  // Crear carpeta Historial si no existe
  system("mkdir -p Historial");

  // Obtener timestamp
  time_t ahora = time(0);
  tm* tiempo_local = localtime(&ahora);
  char timestamp[20];
  strftime(timestamp, sizeof(timestamp), "%Y%m%d%H%M%S", tiempo_local);

  std::string ruta_historial = "Historial/" + usuario + "_" + nombre_doc + "_" + timestamp + ".txt";
  std::ofstream copia(ruta_historial);
  copia << original.rdbuf();
}

void VerYRestaurarHistorial(const std::string& usuario) {
  std::string nombre_doc;
  std::cin.ignore();
  std::cout << BLUE << "Nombre del documento (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string comando = "ls Historial | grep '^" + usuario + "_" + nombre_doc + "_' > historial_temp.txt";
  system(comando.c_str());

  std::ifstream entrada("historial_temp.txt");
  std::vector<std::string> archivos;
  std::string linea;
  int i = 1;
  while (std::getline(entrada, linea)) {
    archivos.push_back(linea);
    std::cout << CYAN << i << ". " << RESET << linea << "\n";
    ++i;
  }
  entrada.close();
  std::remove("historial_temp.txt");

  if (archivos.empty()) {
    std::cout << RED << "❌ No hay historial para este documento.\n" << RESET;
    return;
  }

  int opcion;
  std::cout << GRIS << "\nElija una versión para restaurar (número) o 0 para salir: " << RESET;
  std::cin >> opcion;

  if (opcion == 0) {
    std::cout << GRIS << "↩️  Cancelado. No se restauró ningún archivo.\n" << RESET;
    return;
  }
  
  if (opcion < 1 || opcion > (int)archivos.size()) {
    std::cout << RED << "❌ Opción inválida.\n" << RESET;
    return;
  }

  std::string nombre_archivo = archivos[opcion - 1];
  std::string ruta_origen = "Historial/" + nombre_archivo;
  std::ifstream origen(ruta_origen);
  if (!origen) {
    std::cout << RED << "❌ No se encontró el archivo en el historial.\n" << RESET;
    return;
  }

  // Extraer nombre base del documento
  size_t primero = nombre_archivo.find('_');
  size_t ultimo = nombre_archivo.rfind('_');
  std::string nombre_base = nombre_archivo.substr(primero + 1, ultimo - primero - 1);

  std::string ruta_destino = "Documentos/" + usuario + "_" + nombre_base + ".txt";

  // Guardar versión actual antes de sobrescribir
  std::ifstream actual(ruta_destino);
  if (actual) {
    GuardarEnHistorial(usuario, nombre_base);
  }

  std::ofstream destino(ruta_destino);
  destino << origen.rdbuf();

  std::cout << GREEN << "🔁 Documento restaurado correctamente desde historial.\n" << RESET;
}

void EditarDocumento(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc, nuevo_contenido;
  std::cin.ignore();
  std::cout << BLUE << "\nNombre del documento a editar (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::ifstream archivo_existente(ruta);
  if (!archivo_existente) {
      std::cout << RED << "❌ Documento no encontrado.\n" << RESET;
      return;
  }

  std::cout << CYAN << "Contenido actual:\n" << RESET;
  std::string linea;
  while (std::getline(archivo_existente, linea)) {
      std::cout << linea << "\n";
  }

  archivo_existente.close(); // cerrar antes de copiar al historial

  // Guardar en historial antes de sobrescribir
  GuardarEnHistorial(usuario, nombre_doc);

  std::cout << BLUE << "\nIntroduce el nuevo contenido:\n" << RESET;
  std::getline(std::cin, nuevo_contenido);

  std::ofstream archivo_modificado(ruta);
  archivo_modificado << nuevo_contenido;

  std::cout << GREEN << "✅ Documento actualizado.\n" << RESET;
}

void EditarConNano(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc;
  std::cin.ignore();
  std::cout << BLUE << "\nNombre del documento a abrir con nano (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::ifstream archivo(ruta);
  if (!archivo) {
      std::cout << RED << "❌ Documento no encontrado.\n" << RESET;
      return;
  }

  std::string comando = "nano " + ruta;
  system(comando.c_str());
}

void EliminarDocumento(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc;
  std::cin.ignore();
  std::cout << BLUE << "\nNombre del documento que deseas eliminar (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  if (std::remove(ruta.c_str()) == 0) {
    std::cout << GREEN << "✅ Documento eliminado correctamente.\n" << RESET;
  } else {
    std::cout << RED << "❌ No se pudo eliminar el documento (puede que no exista).\n" << RESET;
  }
}

void VerDetallesDocumento(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc;
  std::cin.ignore();
  std::cout << BLUE << "\nNombre del documento (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);

  std::string ruta = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::string comando = "stat " + ruta;
  std::cout << CYAN << "\n📑 Detalles del documento:\n" << RESET;
  system(comando.c_str());
}

void CompartirDocumento(const std::string& usuario) {
  VerDocumentos(usuario, false);
  std::string nombre_doc, destinatario;
  std::cin.ignore();
  std::cout << BLUE << "\nNombre del documento que deseas compartir (sin el usuario inicial ni la extensión): " << RESET;
  std::getline(std::cin, nombre_doc);
  std::cout << BLUE << "Usuario con quien quieres compartirlo (nombre de usuario): " << RESET;
  std::getline(std::cin, destinatario);

  // Comprobar si el destinatario existe en la base de datos
  bool existe_destinatario = false;
  std::ifstream archivo(BASE_DE_DATOS);
  std::string linea;
  while (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    std::string nombre, apellido, nombre_usuario, telefono, correo, password;
    std::getline(ss, nombre, '|');
    std::getline(ss, apellido, '|');
    std::getline(ss, nombre_usuario, '|');
    std::getline(ss, telefono, '|');
    std::getline(ss, correo, '|');
    std::getline(ss, password, '|');
    if (nombre_usuario == destinatario) {
      existe_destinatario = true;
      break;
    }
  }

  if (!existe_destinatario) {
    std::cout << RED << "❌ El usuario \"" << destinatario << "\" no existe.\n" << RESET;
    return;
  }

  std::string origen = "Documentos/" + usuario + "_" + nombre_doc + ".txt";
  std::string destino = "Compartidos/" + destinatario + "_" + nombre_doc + "_compartido.txt";

  std::ifstream archivo_origen(origen);
  if (!archivo_origen) {
    std::cout << RED << "❌ Documento no encontrado.\n" << RESET;
    return;
  }

  std::ofstream archivo_destino(destino);
  archivo_destino << archivo_origen.rdbuf();

  std::cout << GREEN << "📤 Documento compartido con " << destinatario << ".\n" << RESET;
}

void MenuDocumentos(std::shared_ptr<Usuario> usuario) {
  int opcion;
  std::string nombre_usuario = usuario->GetNombreUsuario();

  do {
      LimpiarPantalla();
      std::cout << CYAN << "--- SECCIÓN DE DOCUMENTOS ---\n" << RESET;
      std::cout << "1. Crear nuevo documento\n";
      std::cout << "2. Ver lista de documentos\n";
      std::cout << "3. Leer documento\n";
      std::cout << "4. Editar documento (sobrescribir)\n";
      std::cout << "5. Editar con nano\n";
      std::cout << "6. Eliminar documento\n";
      std::cout << "7. Ver detalles del documento\n";
      std::cout << "8. Compartir documento\n";
      std::cout << "9. Ver y/o restaurar historial del documento\n";
      std::cout << "10. Volver al menú principal\n";
      std::cout << GRIS << "Seleccione una opción: " << RESET;
      std::cin >> opcion;
      //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      switch (opcion) {
          case 1: CrearDocumento(nombre_usuario); break;
          case 2: VerDocumentos(nombre_usuario, true); continue;
          case 3: LeerDocumento(nombre_usuario); break;
          case 4: EditarDocumento(nombre_usuario); break;
          case 5: EditarConNano(nombre_usuario); break;
          case 6: EliminarDocumento(nombre_usuario); break;
          case 7: VerDetallesDocumento(nombre_usuario); break;
          case 8: CompartirDocumento(nombre_usuario); break;
          case 9: VerYRestaurarHistorial(nombre_usuario); break;
          case 10: break;

          default:
              std::cout << RED << "❌ Opción inválida.\n" << RESET;
      }

      if (opcion != 10) {
        //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << GRIS << "\nPresione Enter para continuar...";
        std::cin.get();
      }


  } while (opcion != 10);
}

