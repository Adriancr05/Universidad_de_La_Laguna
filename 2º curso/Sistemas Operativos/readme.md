# Sistemas Operativos

| **Curso**        | 2º · 1er cuatrimestre · 2024/2025    |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria                 |
| **Departamento** | Ingeniería Informática y de Sistemas |

Asignatura sobre las funciones y la estructura interna de un sistema operativo (procesos, memoria y almacenamiento) y sobre cómo usar sus servicios a nivel avanzado. La parte práctica tiene dos bloques:
- **Automatizar tareas con scripts de Bash.**
- **Programar en C++ sobre la API del sistema** (POSIX): ficheros, memoria mapeada, *sockets* y procesos.

## Temario

| Tema | Contenido |
|------|-----------|
| 1. Introducción | Qué es un sistema operativo, tipos e historia. |
| 2. Estructura | Organización interna de los sistemas operativos. |
| 3. Gestión de procesos | Procesos e **hilos**, comunicación entre procesos, memoria compartida, **sincronización** y **planificación**. |
| 4. Gestión de la memoria | Memoria principal, direcciones virtuales, **paginación** y memoria virtual. |
| 5. Gestión del almacenamiento | Almacenamiento secundario y **sistemas de archivos**. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Bash](1%20-%20Bash) | `infosession.sh`, un script que muestra información de las **sesiones y procesos** del sistema, con filtros y ordenación configurables. |
| 2 | [Servidor de documentos](2%20-%20Servidor%20de%20Documentos) | `docserver`, un **servidor de documentos por TCP** en C++ que sirve archivos y ejecuta programas como contenido dinámico. |

## Proyectos destacados

### 🐚 Información de sesiones en Bash (Práctica 1)

[`infosession.sh`](1%20-%20Bash/infosession.sh) parte de la tabla de procesos de `ps` y la procesa con `awk`, `sort` y `lsof`. Muestra una **tabla de sesiones**, que agrupa los procesos por SID con su número de grupos de procesos, la memoria total y el líder de la sesión, o, con `-e`, la **tabla de procesos** completa.

| Opción | Efecto |
|--------|--------|
| `-u user...` | Solo los procesos de los usuarios indicados. |
| `-d dir` | Solo los procesos que tienen archivos abiertos en `dir` (con `lsof`). |
| `-t` | Solo los procesos con terminal controladora. |
| `-z` | Incluye los procesos con SID 0. |
| `-sm` / `-sg` / `-r` | Ordena por memoria o por número de grupos, o invierte el orden. |

El script comprueba que estén instaladas las herramientas que necesita, detecta las combinaciones de opciones incompatibles y termina con un código de error y un mensaje claro ante cualquier fallo.

### 🌐 Servidor de documentos (Práctica 2)

El servidor se fue ampliando en varias entregas:
1. Primero, un programa que **mapea un archivo en memoria** con `mmap` y lo vuelca por la salida estándar.
2. Después, un servidor que escucha en un **socket TCP** (`socket`, `bind`, `listen`, `accept`) y responde a peticiones `GET <ruta>` con el contenido del archivo o con un código de error (`400`, `403`, `404`, `500`).
3. Por último, **contenido dinámico**: las rutas que empiezan por `/bin/` se ejecutan como programas. Para ello se crea un proceso con `fork`, se redirige su salida a una **tubería** con `pipe` y `dup2`, se ejecuta con `execle` pasándole variables de entorno al estilo CGI (`REQUEST_PATH`, `REMOTE_IP`...) y se espera a que termine con `waitpid`.

En el diseño:
- Los descriptores de archivo y las regiones de memoria mapeada se gestionan con clases **RAII** (`SafeFD` y `SafeMap`), que no se pueden copiar pero sí mover, para que nunca se queden recursos sin liberar.
- Los errores se propagan con **`std::expected`** de C++23 en lugar de excepciones.
- El puerto y el directorio base se toman de las opciones `-p` y `-b`. Si no se indican, se leen de las variables de entorno `DOCSERVER_PORT` y `DOCSERVER_BASEDIR`, y el puerto por defecto es el 8080.

```bash
cd "2 - Servidor de Documentos"
make
./docserver -p 8080 -b ./www &
echo "GET /index.html" | nc localhost 8080
```

El `makefile` compila con `-std=c++23 -Werror` y un conjunto amplio de avisos de GCC, así que requiere **GCC 13 o superior en Linux** (por `std::expected` y `std::format`).

**Tecnologías:** Bash · awk · C++23 · API POSIX (sockets, `mmap`, `fork`/`exec`, tuberías) · Linux
