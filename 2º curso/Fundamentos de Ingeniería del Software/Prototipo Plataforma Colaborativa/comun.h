#pragma once

#include <ctime>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <algorithm>
#include <filesystem>


#include "FicherosDeCabecera/usuario.h"
#include "FicherosDeCabecera/configuracion_perfil.h"

const std::string BASE_DE_DATOS{"OtrosFicheros/base_de_datos.txt"};
const std::string DOMINIO{"@plataforma_colaborativa.com"};

#define RESET    "\033[0m"
#define RED      "\033[31m"
#define GREEN    "\033[32m"
#define BLUE     "\033[34m"
#define ORANGE   "\033[38;5;214m"
#define MAGENTA  "\033[35m"
#define CYAN     "\033[36m"
#define BLANCO   "\033[37m"
#define GRIS     "\033[38;5;250m"
#define BOLD     "\033[1m"
