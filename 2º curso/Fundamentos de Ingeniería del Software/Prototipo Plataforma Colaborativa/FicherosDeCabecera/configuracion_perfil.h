#ifndef CONFIGURACION_PERFIL_H
#define CONFIGURACION_PERFIL_H

#include <memory>
#include "usuario.h"

void MenuConfiguracionPerfil(std::shared_ptr<Usuario>& usuario);
void CambiarContraseña(std::shared_ptr<Usuario>& usuario);
void CambiarNombreUsuario(std::shared_ptr<Usuario>& usuario);
void CambiarCorreo(std::shared_ptr<Usuario>& usuario);
void GuardarCambios(const Usuario& usuario_original, const Usuario& usuario_modificado);

#endif