#!/bin/bash

# infosession - Un script que proporciona información acerca de la sesión

##### Comprobación de las herramientas necesarias

# Array con las herramientas necesarias
REQUIRED_TOOLS=("awk" "lsof" "ps" "grep" "sort")

# Comprueba la disponibilidad de las herramientas y redirecciina la salida a /dev/null para que el mensaje no se muestre en pantalla
check_tools() {
  for tool in "${REQUIRED_TOOLS[@]}"; do
    if ! command -v "$tool" > /dev/null; then
      error_exit "Error: El comando '$tool' no está instalado."
    fi
  done
}

check_tools

##### Constantes

# Variable que contiene la tabla de procesos formateada sin cabecera
PROCESSES=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header |\
awk '{
  cmd = "";
  for (i=7; i<=NF; i++) {
    cmd = cmd $i " ";
  }
  printf "%8s %7s %7s %7.7s %7s %7s    %.65s\n", $1, $2, $3, $4, $5, $6, cmd
}')

##### Funciones

# Función para gestionar los errores
error_exit() {
  printf "${1:-"Error desconocido"}\n" 1>&2
  exit 1
}

# Función para gestionar las opciones del script
check_params() {
  if [ $flag_sg -eq 1 ] && [ $flag_e -eq 1 ]; then
    error_exit "La opción -sg no es compatible con la opción -e"
  elif [ $flag_sg -eq 1 ] && [ $flag_sm -eq 1 ]; then
    error_exit "La opción -sg no es compatible con la opción -sm"
  fi
}

# Imprime la ayuda del comando
usage() {
  echo "infosession.sh [-h] [-e] [-z] [-u user1...] [-d dir] [-t] [-sm] [-r]"
  echo "infosession.sh [-h] [-z] [-u user1...] [-d dir] [-t] [-sg] [-r]"
  echo "-h         Muestra la ayuda del comando."
  echo "-e         Muestra la tabla de procesos, de no poner esta opción se mostrará la tabla de sesiones."
  echo "-z         Muestra los procesos con sid 0."
  echo "-u user    Muestra los procesos del usuario indicado."
  echo "-d dir     Muestra los procesos que tengan abiertos archivos en el directorio especificado por dir."
  echo "-t         Muestra los procesos que tienen una terminal controladora asociada."
  echo "-sm        El ordenamiento será por el porcentaje de memoria consumido."
  echo "-sg        El ordenamiento será por el número de grupos de procesos en cada sesión."
  echo "-r         Se invertirá cualquiera de los ordenamientos."
}

# Imprime una tabla sin cabecera ordenada dependiendo del parámetro
sort_table() {
  local table="echo \"\$PROCESSES\" | sort -k"
  case $1 in
    sid)     table+="1 -n";;
    pgid)    table+="2 -n";;
    pid)     table+="3 -n";;
    user)    table+="4";;
    tty)     table+="5";;
    %mem)    table+="6 -n";;
    cmd)     table+="7";;
    reverse) table+="4 -r";;
    *)       table+="4";;
  esac
  [ "$2" == "reverse" ] && table+=" -r"
  eval "$table"
}

# Utiliza la función sort_table para ordenar la tabla según las opciones indicadas
sorted_table() {
  [ $flag_sm -eq 1 ] && mem="%mem"
  [ $flag_r -eq 1 ] && reverse+="reverse"
  sort_table "$mem" "$reverse"
}

# Imprime la tabla de procesos construyendo un awk dependiendo de los filtros
print_processes() {
  local command="awk 'BEGIN {print \"     SID    PGID     PID    USER      TT    %MEM    CMD\"}"
  # Filtro de la opción -u
  [ $flag_u -eq 0 ] && command+=" \$4 == \"$USER\"" || command+=" \$4 ~ /$usernames/"
  # Filtro de la opción -z
  [ $flag_z -eq 0 ] && command+=" && \$1 > 0"
  # Filtro de la opción -d
  if [ $flag_d -eq 1 ]; then
    local pids=$(lsof +d "$dir" | awk 'NR > 1 {printf "|%s", $2}')
    pids="^(${pids:1})$"
    command+=" && \$3 ~ /$pids/"
  fi
  # Filtro de la opción -t
  [ $flag_t -eq 1 ] && command+="&& \$5 != \"?\"'" || command+="'"
  # Ejecución del awk final combinado con el ordenamiento indicado
  sorted_table | eval "$command"
}

# Crea un comando sort adecuado a las opciones elegidas
sort_sessions() {
  local sort_sessions="sort"
  [ $flag_sm -eq 0 ] && [ $flag_sg -eq 0 ] && sort_sessions+=" -k5"
  [ $flag_sm -eq 1 ] && sort_sessions+=" -k3 -n"
  [ $flag_sg -eq 1 ] && sort_sessions+=" -k2 -n"
  [ $flag_r -eq 1 ] && sort_sessions+=" -r"
  eval "$sort_sessions"
}

# Imprime la tabla de sesiones, llamando previamente a print_processes para el filtrado
print_sessions() {
  local sessions_table
  sessions_table=$(print_processes | awk 'NR > 1' | sort -n -k1,1 -k2,2 -k3,3 | awk '
  {
    if ($1 == sid) {
      if ($2 != group) {
        group++;
        group = $2;
      }
      total_mem += $6;
    } else {
      if (sid != "") {
        printf "%8s %7s %7.2f %7.7s %7s %7s    %.65s\n", sid, number_groups, total_mem, pid, user, tty, cmd;
      }
      sid = $1;
      group = $2;
      number_groups = 1;
      total_mem = $6;
      pid = $3;
      user = $4;
      tty = $5;
      cmd = "";
      for (i=7; i<=NF; i++) {
        cmd = cmd $i " ";
      }
    }
  }
  END {
    if (sid != "") {
      printf "%8s %7s %7.2f %7.7s %7s %7s    %.65s\n", sid, number_groups, total_mem, pid, user, tty, cmd;
    }
  }')
  echo "     SID    Nº G    %MEM     PID    USER      TT    CMD"
  echo "$sessions_table" | sort_sessions
}

##### Programa principal

# Variables para saber que opción hay que realizar
usernames=""
dir=""
flag_e=0
flag_z=0
flag_u=0
flag_d=0
flag_t=0
flag_sm=0
flag_sg=0
flag_r=0

# Bucle para leer los argumentos que pasa el usuario
while [ "$1" != "" ]; do
  case $1 in
    -h)
      usage
      exit 0
      ;;
    -e) flag_e=1;;
    -z) flag_z=1;;
    -u)
      flag_u=1
      shift
      if [ -z "$1" ]; then
        error_exit "Error: Falta un nombre de usuario después de -u"
      fi
      while [ "$1" != "" ]; do
        if ! grep -q "^$1:" /etc/passwd; then
          if [[ "$1" == -* ]]; then
            break
          fi
          error_exit "Error: El nombre de usuario '$1' no pertenece a la lista de usuarios del sistema"
        else
          usernames+="|${1:0:7}"
        fi
        shift
      done
      usernames="^(${usernames:1})$"
      continue
      ;;
    -d)
      flag_d=1
      shift
      dir=$1
      if [ -z "$dir" ] || [ ! -d "$dir" ]; then
        error_exit "Error: Falta una ruta de directorio después de -d"
      fi
      ;;
    -t) flag_t=1;;
    -sm) flag_sm=1;;
    -sg) flag_sg=1;;
    -r) flag_r=1;;
    *) error_exit "$0: opción inválida -- '$1'\nPruebe '$0 -h' para más información.";;
  esac
  shift
done

# Se comprueban que no hayan opciones que no puedan estar juntas
check_params

# El programa tiene dos comportamientos distintos: con -e y sin -e
if [ $flag_e -eq 1 ]; then
  print_processes
else
  print_sessions
fi

# Fin del scripts
exit 0
