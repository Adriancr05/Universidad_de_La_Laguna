# 2º curso · Grado en Ingeniería Informática

**Universidad de La Laguna · Curso 2024/2025 · 60 ECTS**

El segundo curso baja al nivel del **sistema**:
- El **sistema operativo** y su API.
- La **arquitectura del computador** descrita en Verilog.
- Las **redes** y los servicios de una organización en **Linux** y **Windows Server**.

Al mismo tiempo, la programación en **C++** se vuelve más avanzada, con plantillas, polimorfismo, autómatas y algoritmos, y aparecen el **proceso de desarrollo de software** y los aspectos **éticos y legales** de la profesión. Cada carpeta tiene su propio readme con el temario de la guía docente y una descripción de lo que hice.

## Asignaturas

| 1er cuatrimestre | 2º cuatrimestre |
|------------------|-----------------|
| [Computabilidad y Algoritmia](Computabilidad%20y%20Algoritmia) | [Administración de Sistemas](Administración%20de%20Sistemas) |
| [Estadística](Estadística) | [Algoritmos y Estructuras de Datos Avanzadas](Algoritmos%20y%20Estructuras%20de%20Datos%20Avanzadas) |
| [Estructura de Computadores](Estructura%20de%20Computadores) | [Código Deontológico y Aspectos Legales](Código%20Deontológico%20y%20Aspectos%20Legales) |
| [Inglés Técnico](Inglés%20Técnico) | [Fundamentos de Ingeniería del Software](Fundamentos%20de%20Ingeniería%20del%20Software) |
| [Sistemas Operativos](Sistemas%20Operativos) | [Redes y Sistemas Distribuidos](Redes%20y%20Sistemas%20Distribuidos) |

Todas las asignaturas son de 6 ECTS.

## ⭐ Proyectos destacados

### 🌐 Servidor de documentos sobre la API POSIX · [Sistemas Operativos](Sistemas%20Operativos)

Servidor en C++23 construido en varias entregas. Empieza mapeando archivos en memoria con `mmap`, después atiende peticiones `GET` por un **socket TCP** y al final genera **contenido dinámico**: ejecuta programas al estilo CGI con `fork`, `pipe`, `dup2` y `execle`. Los recursos del sistema se gestionan con clases **RAII** y los errores se propagan con `std::expected`.

### 📡 Servidor FTP concurrente · [Redes y Sistemas Distribuidos](Redes%20y%20Sistemas%20Distribuidos)

Implementación en C++ con *sockets* de un subconjunto de la **RFC 959**, compatible con el cliente `ftp` estándar. Atiende a cada cliente en su propio hilo, admite los modos de datos **activo** y **pasivo** y permite subir, descargar y listar ficheros. Se comprueba con una batería de pruebas en `pytest`.

### 🔢 Números grandes, calculadora RPN y árboles AVL · [Algoritmos y Estructuras de Datos Avanzadas](Algoritmos%20y%20Estructuras%20de%20Datos%20Avanzadas)

Biblioteca de **números de tamaño arbitrario**, construida en tres prácticas:
- Enteros, naturales y racionales en cualquier base, con plantillas especializadas para la base 2.
- Una jerarquía polimórfica que permite operar números de tipos distintos en una **calculadora en notación polaca inversa**.
- Excepciones propias para cada error.

Las prácticas siguientes implementan una **tabla hash** configurable con dispersión abierta o cerrada, algoritmos de ordenación con traza y un **árbol AVL** que muestra cada rotación.

### 🤖 Simulador de autómatas y gramáticas en FNC · [Computabilidad y Algoritmia](Computabilidad%20y%20Algoritmia)

Un simulador que lee un autómata finito desde fichero y decide qué cadenas acepta. Sirve igual para un DFA que para un NFA, porque sigue el conjunto de estados activos. Lo acompañan un transformador de gramáticas a **forma normal de Chomsky** y dos algoritmos geométricos, el **árbol de expansión mínima** (voraz) y **QuickHull** (divide y vencerás), que exportan el resultado a Graphviz.

### 🧠 ALU y CPU de un solo ciclo en Verilog · [Estructura de Computadores](Estructura%20de%20Computadores)

Una **ALU de 4 bits** construida de abajo arriba, desde los semisumadores, y el camino de datos de una **CPU Harvard** de un solo ciclo, cuyas señales de control se simulan ciclo a ciclo en GTKWave. En la modificación hecha en clase se amplió el procesador con **saltos relativos al PC**.

### 🏢 Infraestructura de una organización en Linux y Windows · [Administración de Sistemas](Administración%20de%20Sistemas)

Un dominio Linux centralizado con **FreeIPA**, que integra DNS, Kerberos, LDAP y una autoridad certificadora, con los directorios de los usuarios por **NFS**. En Windows, un bosque de **Active Directory** con usuarios creados por **scripts de PowerShell** a partir de un CSV, **GPO** por departamento y **DFS**. Se completó con un vídeo en grupo sobre copias de seguridad con **BorgBackup** y **restic**.

### 👥 CollabTask: prototipo ágil en equipo · [Fundamentos de Ingeniería del Software](Fundamentos%20de%20Ingeniería%20del%20Software)

Plataforma de trabajo colaborativo especificada con **UML**, desde los casos de uso hasta los diagramas de secuencia. Después se construyó en dos *sprints* como aplicación de consola en C++ por un equipo de seis personas, con **historias de usuario**, Trello y GitHub con ramas y *pull requests*. Tiene cuentas con roles, documentos con historial de versiones, espacios de trabajo, tareas y contactos.

## Tecnologías del curso

| Área | Herramientas |
|------|--------------|
| Programación | C++17/20/23 · Bash · awk · Make · CMake · pytest |
| Sistemas | Linux · API POSIX · FreeIPA · NFS · Windows Server · Active Directory · PowerShell · BorgBackup · restic |
| Redes | Wireshark · FRR · Sockets |
| Hardware | Verilog · Icarus Verilog · GTKWave |
| Modelado y gestión | JFLAP · Graphviz · UML · Trello · Git y GitHub |
| Estadística | R · RStudio |
