#pragma once // Evita múltiples inclusiones del archivo durante la compilación

#include <iostream>
#include <string>

// Enum para representar los roles disponibles para un usuario
enum class Rol { LECTOR, EDITOR, MODERADOR, ADMIN };

// Convierte un string a un valor del enum Rol
Rol StringToRol(const std::string& rol);

// Convierte un valor del enum Rol a string
std::string RolToString(Rol rol);

// Clase que representa a un usuario del sistema
class Usuario {
 public:
  // Constructor que inicializa los atributos del usuario
  Usuario(std::string nombre, std::string apellido, std::string nombre_de_usuario,
          std::string telefono, std::string correo_electronico, std::string contraseña,
          std::string rol = "EDITOR")
    : nombre_(nombre), apellido_(apellido), nombre_de_usuario_(nombre_de_usuario),
      telefono_(telefono), correo_electronico_(correo_electronico),
      contraseña_(contraseña), rol_(StringToRol(rol)) {}

  // Métodos getter (lectores de atributos)
  std::string GetNombre() const { return nombre_; }
  std::string GetApellido() const { return apellido_; }
  std::string GetNombreUsuario() const { return nombre_de_usuario_; }
  std::string GetTelefono() const { return telefono_; }
  std::string GetCorreo() const { return correo_electronico_; }
  std::string GetContraseña() const { return contraseña_; }

  // Establece un nuevo rol al usuario
  void SetRol(Rol nuevoRol) { rol_ = nuevoRol; }

  // Devuelve el rol como string
  std::string GetRol() const { return RolToString(rol_); }

 private:
  // Atributos del usuario
  std::string nombre_;
  std::string apellido_;
  std::string nombre_de_usuario_;
  std::string telefono_;
  std::string correo_electronico_;
  std::string contraseña_;
  Rol rol_; // Rol del usuario (como enum)
};