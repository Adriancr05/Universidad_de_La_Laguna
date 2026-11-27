# Administración de Sistemas

| **Curso**        | 2º · 2º cuatrimestre · 2024/2025 |
| ---------------- | -------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria             |
| **Departamento** | Física (Física Aplicada)         |

Asignatura sobre cómo diseñar, poner en marcha y gestionar la infraestructura informática de una organización. Se trabaja con **servicios centralizados** en los dos entornos habituales: **Linux** (FreeIPA, LDAP, Kerberos, NFS) y **Windows Server** (Active Directory, directivas de grupo, DFS). Cada práctica plantea una organización ficticia en la que hay que dar de alta usuarios y grupos, proteger sus recursos y aplicar una política de seguridad.

## Temario

| Módulo | Contenido |
|--------|-----------|
| I. Introducción | Introducción a la administración de sistemas. Instalación del sistema operativo. |
| II. Linux | Usuarios y grupos en administración local. Gestión de recursos. **Servicios de directorio y autenticación centralizada**. Datos centralizados con **NFS** y *autofs*. |
| III. Windows | **Directorio Activo** y DNS. Conceptos de AD y diseño lógico y físico. Gestión de usuarios y de recursos. **Directivas de grupo (GPO)**. Sistema de archivos distribuido (**DFS**) e implementación de *sites*. |
| IV. Servicios de red | DHCP. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Usuarios y protección en Linux](1%20-%20Usuarios%20y%20Protección%20en%20Linux) | Dar de alta las cuentas de una organización con grupos primarios y suplementarios y proteger sus recursos con permisos, bits **SETUID/SETGID**, *sticky bit* y **ACL**. |
| 2 | [FreeIPA / NFS](2%20-%20FreeIPA%20%3A%20NFS) | Montar un dominio Linux centralizado con **FreeIPA** y compartir los directorios de los usuarios por **NFS** con automontaje. |
| 3 | [Usuarios y protección en Windows](3%20-%20Usuarios%20y%20Protección%20en%20Windows%202K) | Desplegar un bosque de **Active Directory** con un dominio raíz y un subdominio, crear los usuarios con **scripts de PowerShell** y controlar el acceso a las carpetas compartidas de cada proyecto. |
| 4 | [Administración del Directorio Activo](4%20-%20Administración%20del%20Directorio%20Activo) | Organizar el dominio en **unidades organizativas**, aplicar **GPO** a cada departamento, delegar el control y configurar **DFS**. |
| 5 | [Respaldo de la información](5%20-%20Respaldo%20de%20la%20Información) | Trabajo en grupo: vídeo de menos de 5 minutos sobre la importancia de las **copias de seguridad** y su implantación en las máquinas Linux de las prácticas con **BorgBackup** y **restic**. |

## Proyectos destacados

### 🐧 Dominio Linux con FreeIPA y NFS (Práctica 2)

La [memoria](2%20-%20FreeIPA%20%3A%20NFS/FreeIPA%3ANFS.pdf), hecha en pareja, recorre todos los servicios que forman FreeIPA a partir de un servidor y una máquina cliente:

- **Usuarios y contraseñas** gestionados desde la interfaz web y desde la línea de comandos.
- **DNS**: registros NS, A, SRV y SOA, TTL, actualizaciones dinámicas y resolución inversa.
- **Kerberos**: análisis del protocolo de autenticación con *tickets*.
- **LDAP**: organización de usuarios y grupos, mecanismos de autenticación y búsquedas con `ldapsearch`.
- **Autoridad certificadora (Dogtag)**: emisión de certificados, cifrado y descifrado de ficheros con las claves de otro usuario y firma digital.
- **NFS**: directorio personal de cada usuario y carpetas compartidas que se montan automáticamente en el cliente.

### 🪟 Alta de usuarios en Active Directory con PowerShell (Práctica 3)

En lugar de crear las cuentas a mano, los scripts de [`src/`](3%20-%20Usuarios%20y%20Protección%20en%20Windows%202K/src) leen un fichero CSV con el formato `usuario,unidad_organizativa,grupo1,grupo2,...` y, para cada línea:

1. Comprueban si el usuario ya existe en el dominio y, si es así, lo omiten.
2. Crean la **unidad organizativa** si todavía no existe.
3. Crean la cuenta con su UPN y le asignan una unidad de red `N:` que apunta a su carpeta personal en el servidor de ficheros.
4. Crean esa carpeta personal y le dan **control total** solo a su propietario mediante una ACL.
5. Crean los grupos globales que falten y añaden el usuario a cada uno.

`create_users.ps1` funciona con los dos dominios del bosque, que se indican con el parámetro `-Domain`. `create_user_father.ps1` y `create_user_son.ps1` son las versiones para cada dominio por separado.

```powershell
.\create_users.ps1 -Path .\users_father.csv -Domain bosque.lan
```

### 🗂️ Directivas de grupo (Práctica 4)

El [esquema](4%20-%20Administración%20del%20Directorio%20Activo/Esquema.pdf) recoge la ruta de configuración de cada directiva aplicada:
- Redirección de la carpeta *Música* al servidor de ficheros.
- Ocultar el reloj, el icono de red o determinadas unidades según el departamento.
- Fondo de pantalla para un grupo concreto.
- Mensaje de inicio de sesión como directiva de equipo.

### 💾 Copias de seguridad con BorgBackup y restic (Trabajo 5)

El [vídeo](5%20-%20Respaldo%20de%20la%20Información/Respaldo%20de%20la%20Información.mp4) empieza explicando por qué una organización necesita una estrategia de respaldo: fallos de disco, borrados accidentales y *ransomware*. Después hace, con cada herramienta, el ciclo completo de una copia de seguridad:

| Paso | BorgBackup | restic |
|------|------------|--------|
| Crear el repositorio | `borg init --encryption=repokey` | `restic init` (protegido con contraseña) |
| Hacer la copia de `/home` y `/etc` | `borg create repo::server-{now:%Y-%m-%d}` | `restic backup` |
| Automatizar | Copias diarias y limpieza con `borg prune` desde `crontab` | Un *script* programado con `cron` |
| Listar y restaurar | `borg list`, `borg extract` y `borg mount` | `restic snapshots` y `restic restore` |

**Tecnologías:** Linux · FreeIPA · LDAP · Kerberos · NFS · Windows Server 2019 · Active Directory · PowerShell · BorgBackup · restic
