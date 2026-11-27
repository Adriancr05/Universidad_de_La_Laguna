#ifndef TAREAS_H
#define TAREAS_H

#include "../comun.h" // Inclusión de utilidades y definiciones comunes

// Estructura que representa una tarea
struct Tarea {
  std::string nombre;
  std::string creador;
  std::vector<std::string> destinatarios;
  std::string fecha_limite;
  std::string descripcion;
};

// Declaraciones de funciones para manejar tareas
void MenuTareas(std::shared_ptr<Usuario> usuario);
void CrearTarea(const std::string& usuario_actual);
void VerListaTareas(const std::string& usuario_actual);
void VerTareaEspecifica(const std::string& usuario_actual);
void EliminarTarea(const std::string& usuario_actual);
bool EsMiembroDeTarea(const Tarea& tarea, const std::string& usuario);
std::vector<Tarea> CargarTareas();
void GuardarTareas(const std::vector<Tarea>& tareas);

#endif
