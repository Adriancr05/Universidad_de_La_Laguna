# Fundamentos de Ingeniería del Software

| **Curso**        | 2º · 2º cuatrimestre · 2024/2025     |
| ---------------- | ------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria                 |
| **Departamento** | Ingeniería Informática y de Sistemas |

Primera asignatura del grado sobre el **proceso** de desarrollo de software, más allá de la programación: ciclos de vida, calidad, metodologías y modelado. Todas las prácticas de laboratorio giran en torno a un mismo supuesto, **CollabTask**, una plataforma de trabajo colaborativo:
- Se especifica con **UML**, desde los casos de uso hasta los diagramas de secuencia.
- Se construye un prototipo con **metodologías ágiles** en un equipo de seis personas.

## Temario

| Bloque | Contenido |
|--------|-----------|
| I. Fundamentos | Problemas y evolución del software. Fundamentos de la ingeniería del software y de los sistemas de información. |
| II. Producto y proceso | Características y aplicaciones del software. **Proceso y ciclo de vida**. Estándares, **calidad** y métricas. |
| III. Herramientas, técnicas y prácticas | **Arquitectura** del software. Estrategias y herramientas. Buenas prácticas. |
| IV. Metodologías | Paradigmas de desarrollo. Metodologías **pesadas** y **ágiles**. |

## Prácticas de laboratorio

📁 [`Prácticas/`](Prácticas)

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 0 | Plataforma de trabajo colaborativo | Descripción de **CollabTask**, que une la gestión de tareas y documentos de Notion con la comunicación de Slack, y su glosario. |
| 1 | Diagrama de casos de uso | Actores del sistema y **diagrama de casos de uso** de la plataforma. |
| 2 | Especificación de casos de uso | **Especificación detallada** de cada caso de uso: precondiciones, flujo principal, flujos alternativos y postcondiciones. |
| 3 | Diagrama de actividades | **Diagramas de actividades** de los procesos principales: gestionar proyectos, mandar mensajes, conectar con otras herramientas... |
| 4 | Diagrama de clases | **Modelo de clases** del dominio con sus atributos, operaciones y relaciones. |
| 5 | Diagramas de secuencia | Interacción entre objetos en los escenarios principales. |
| 6 | Desarrollo ágil (I) | Primer incremento del prototipo: **historias de usuario**, programación en parejas y pruebas. |
| 7 | Desarrollo ágil (II) | Segundo incremento: priorización de historias, **estimación de esfuerzo** y seguimiento de cada tarea. |

Cada carpeta incluye el enunciado (`FIS-Lab-N.pdf`) y la memoria entregada. Las prácticas 0 a 5 son individuales.

### Ejercicios de teoría

📁 [`Ejercicios/`](Ejercicios)
1. Los problemas del desarrollo de software y la idea de la "bala de plata".
2. Mapa conceptual de la ingeniería del software a partir del **SWEBOK**.
3. Resumen y opinión sobre el futuro del desarrollo de software.
4. Cuadro resumen de los modelos de ciclo de vida del software.

## Proyecto destacado: prototipo de plataforma colaborativa

📁 [`Prototipo Plataforma Colaborativa/`](Prototipo%20Plataforma%20Colaborativa)

Aplicación de consola en C++ construida en dos *sprints* (prácticas 6 y 7) por un equipo de seis personas. Cada miembro tenía un rol: un **mánager**, un **cliente**, que fijaba y priorizaba las historias de usuario, y cuatro **programadores**. El equipo trabajó con un tablero de **Trello**, un repositorio común en **GitHub** con una rama por funcionalidad y *pull requests*, y reuniones de seguimiento cada dos días.

| Módulo | Funcionalidad |
|--------|---------------|
| Cuentas | Registro con validación del correo, inicio de sesión con la contraseña oculta al escribirla y configuración del perfil. |
| Roles | Usuarios **ADMIN**, **EDITOR** y **LECTOR**. El administrador puede cambiar los roles y supervisar la actividad de los equipos. |
| Documentos | Crear, leer, editar (también con `nano`), compartir y eliminar documentos, con un **historial de versiones** desde el que restaurar una versión anterior. |
| Espacios de trabajo | Crear espacios con nombre, descripción y miembros, y gestionarlos. |
| Tareas | Crear tareas con fecha límite y miembros asignados, listarlas y consultarlas. |
| Contactos | Lista de contactos de cada usuario. |

Mis historias de usuario en el segundo *sprint* fueron la **lista de contactos**, la **creación de espacios de trabajo** y la **lista de tareas**.

Los datos se guardan en ficheros de texto en las carpetas `OtrosFicheros/`, `Documentos/`, `Compartidos/`, `Historial/` y `Tareas/`. Los usuarios de ejemplo son personajes ficticios.

```bash
cd "Prototipo Plataforma Colaborativa"
make
./plataforma_colaborativa
```

**Tecnologías:** UML · Metodologías ágiles (XP) · Trello · Git y GitHub · C++17 · Make
