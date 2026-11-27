#ifndef SECCION_ESPACIOS_DE_TRABAJO
#define SECCION_ESPACIOS_DE_TRABAJO

#include "../comun.h" // Definiciones comunes y colores para consola

// Declaraciones de funciones relacionadas con la gestión de espacios de trabajo
void MenuEspaciosDeTrabajo(std::shared_ptr<Usuario> usuario);
void CrearEspacioDeTrabajo(const std::string&);
void VerEspaciosDeTrabajo(const std::string&);
void VerDetallesEspacioDeTrabajo(const std::string&);
void ModificarNombre(const std::string&);
void ModificarDescripcion(const std::string&);
void AñadirUsuarios(const std::string&);
void EliminarUsuarios(const std::string&);
void EliminarEspacioDeTrabajo(const std::string&);

#endif
