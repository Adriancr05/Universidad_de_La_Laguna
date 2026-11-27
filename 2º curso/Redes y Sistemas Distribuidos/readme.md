# Redes y Sistemas Distribuidos

| **Curso**        | 2º · 2º cuatrimestre · 2024/2025  |
| ---------------- | --------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria              |
| **Departamento** | Ingeniería Industrial (Ingeniería Telemática) |

Asignatura sobre cómo funcionan las **redes de computadores** e Internet, recorriendo la pila de protocolos de abajo arriba hasta llegar a las **aplicaciones distribuidas**. Las prácticas cubren tres niveles distintos:
- Analizar tráfico real con **Wireshark**.
- Configurar el **enrutamiento** de una red de routers.
- Programar con ***sockets*** un servidor que implementa un protocolo de aplicación real.

## Temario

| Tema | Contenido |
|------|-----------|
| 1. Introducción | Redes, modelos **OSI** y **TCP/IP**, dispositivos de red. |
| 2. Nivel físico | Medios de transmisión, codificación y modulación, capacidad del canal, ADSL. |
| 3. Nivel de enlace | Acceso al medio, **Ethernet** y **Wi-Fi**, ARP, *switches* y **VLAN**. |
| 4. Nivel de red | Plano de datos (router, **IPv4/IPv6**, retardos) y plano de control (**RIP**, **OSPF**, **BGP**). SDN y OpenFlow. ICMP, control de congestión, **DHCP** y **NAT**. |
| 5. Nivel de transporte | Parada y espera, ventana deslizante, **UDP** y **TCP** (conexión, control de flujo y de congestión). |
| 6. Aplicación y sistemas distribuidos | Paradigmas **cliente-servidor** y **P2P**. Servicios DNS, SNMP y HTTP. APIs de objetos distribuidos. Privacidad y seguridad. |

## Prácticas

Cada carpeta contiene el enunciado y la memoria entregada.

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Análisis de protocolos](1%20-%20Análisis%20de%20Protocolos) | Captura e interpretación con **Wireshark** de tramas Ethernet y paquetes ARP, IP, ICMP, UDP, TCP y HTTP, campo a campo. Incluye una reflexión sobre la ética del análisis de tráfico. |
| 2 | [Direccionamiento IP y enrutamiento](2%20-%20Direccionamiento%20IP%20y%20Enrutamiento) | Direccionamiento de varias subredes y configuración de routers con **FRR** (`vtysh`): rutas estáticas y por defecto, y después enrutamiento dinámico con **RIP**. |
| 3 | [Sockets Programming](3%20-%20Sockets%20Programming) | **Servidor FTP** en C++ con *sockets* POSIX. La memoria está en inglés. |

## Proyectos destacados

### 📂 Servidor FTP concurrente (Práctica 3)

[`ftp_server_cpp/`](3%20-%20Sockets%20Programming/ftp_server_cpp) implementa un subconjunto del protocolo FTP de la **RFC 959**, suficiente para trabajar con el cliente `ftp` estándar:

- **Un hilo por cliente**, de forma que varias transferencias pueden ir a la vez.
- **Conexión de control** con los comandos `USER`, `PASS`, `PWD`, `TYPE I`, `SYST` y `QUIT`, y respuestas con los códigos de la RFC.
- **Conexión de datos** en los dos modos:
  - **Activo** (`PORT`): el servidor se conecta al puerto que le indica el cliente.
  - **Pasivo** (`PASV`): el servidor abre un puerto y espera a que el cliente se conecte.
- Subida (`STOR`) y descarga (`RETR`) de ficheros y listado del directorio (`LIST`).
- Control de estado: `RETR`, `STOR` y `LIST` solo se aceptan después de haber abierto una conexión de datos.

La carpeta [`ftp_server_testing/`](3%20-%20Sockets%20Programming/ftp_server_testing) contiene la batería de pruebas automáticas de la práctica, escrita con `pytest`. Comprueba las subidas, las descargas y los listados en modo activo y en modo pasivo, y que el servidor se cierre de forma ordenada.

```bash
cd "3 - Sockets Programming/ftp_server_cpp"
cmake .
make
./ftp_server 2121

# En otra terminal
ftp -d localhost 2121
```

### 🛣️ Enrutamiento estático y RIP (Práctica 2)

La [memoria](2%20-%20Direccionamiento%20IP%20y%20Enrutamiento/Direccionamiento%20IP%20y%20Enrutamiento.pdf) documenta paso a paso:
1. Configuración de los PC y de las interfaces de los routers.
2. Tablas de enrutamiento estáticas y una ruta por defecto, con pruebas de conectividad entre todas las redes.
3. Activación de **RIP** y análisis del tráfico que genera.
4. Interfaces pasivas, el comando `neighbor` y la **autenticación** de los mensajes RIP.
5. Propagación de la ruta por defecto.

**Tecnologías:** Wireshark · FRR · C++ · Sockets POSIX · CMake · pytest · Linux
