#ifndef SECCION_DOCUMENTOS_H
#define SECCION_DOCUMENTOS_H

#include <ctime>          // Para manejar fechas y horas
#include "../comun.h"     // Utilidades compartidas

// Declaraciones de funciones para gestionar documentos
void CrearDocumento(const std::string&);
void VerDocumentos(const std::string&, bool);
void LeerDocumento(const std::string&);
void EditarDocumento(const std::string&);
void EditarConNano(const std::string&);
void EliminarDocumento(const std::string&);
void VerDetallesDocumento(const std::string&);
void CompartirDocumento(const std::string&);
void MenuDocumentos(std::shared_ptr<Usuario> usuario);
void GuardarEnHistorial(const std::string& usuario, const std::string& nombre_doc);
void VerHistorialDocumento(const std::string& usuario);
void RestaurarDesdeHistorial(const std::string& usuario);

#endif
