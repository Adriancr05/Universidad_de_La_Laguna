# Programación de Aplicaciones Interactivas

| **Curso**        | 3º · 2º cuatrimestre · 2025/2026                     |
| ---------------- | ---------------------------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria · Itinerario de Computación     |
| **Departamento** | Ingeniería Informática y de Sistemas                 |

Desarrollo de **aplicaciones web interactivas** con **JavaScript** y, sobre todo, **TypeScript**. La asignatura empieza por el lenguaje y las buenas prácticas: guía de estilo de Google, tests con **Jest**, documentación con **TypeDoc**, principios **SOLID** y UML. Después pasa a la programación gráfica con la **API Canvas**, el diseño de interfaces con HTML, CSS y **Bulma**, y la **programación orientada a eventos** con el patrón **MVC**. Las últimas prácticas se construyen con **Vite** y se despliegan en **GitHub Pages** con **GitHub Actions**.

## Temario

| Tema | Contenido |
|------|-----------|
| 1. Programación en TypeScript / JavaScript | El lenguaje, funciones, cadenas, arrays y JSON. Tests con Jest y depuración. **Programación orientada a objetos**, principios SOLID y UML. Patrones de diseño, **MVC** y MVVM. SonarQube, integración continua con Vite y GitHub Actions. Introducción a Phaser y React. |
| 2. Programación de gráficos 2D y 3D | La **API Canvas 2D**: dibujo, transformaciones, coordenadas y animación. |
| 3. Interfaces gráficas de usuario | HTML, **CSS** y el framework **Bulma**. |
| 4. Programación orientada a eventos | Eventos del DOM, gestores de eventos, `requestAnimationFrame` y aplicaciones de una sola página (SPA). |
| 5. Aplicaciones de escritorio, web y móviles | Aplicaciones web con Vite, despliegue en GitHub Pages y frameworks como Phaser y React. |
| 6. Visualización de datos | Representación gráfica de datos, como el gráfico de barras de la práctica 8. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Entorno de desarrollo](1%20-%20Entorno%20de%20desarrollo.%20Web%20Server.%20Jutg) | Servidor web estático con **Express** y primeras páginas: aproximación de π y pelotas rebotando. |
| 2 | [Introducción a JavaScript](2%20-%20Introduction%20to%20JavaScript) | 16 problemas de **Jutge** resueltos en JavaScript con Node.js. |
| 3 | [Exercism (JavaScript)](3%20-%20Exercism%20%28JavaScript%29) | Ejercicios del track de JavaScript de **Exercism** y más problemas de Jutge. |
| 4 | [Introducción a TypeScript](4%20-%20Introduction%20to%20TypeScript) | Problemas de Jutge y del track de TypeScript de Exercism, documentados con **TypeDoc**. |
| 5 | [Diseño orientado a objetos](5%20-%20OO%20Design) | **Tres en raya** y el problema de las **N reinas** con clases, tests de Jest y TypeDoc. |
| 7 | [API Canvas](7%20-%20Canvas%20API) | Jerarquía de figuras (rectángulo, cuadrado, triángulo, círculo) dibujadas en un canvas, con tests. |
| 8 | [Visualización de datos JSON](8%20-%20JSON%20Data%20Visualization) | **Gráfico de barras** de los discos más vendidos, con los datos obtenidos de un JSON a través de un servidor Express. |
| 9 | [API Canvas 2](9%20-%20Canvas%20API%202) | Representación de **funciones matemáticas** escritas por el usuario (con mathjs) y de elipses. |
| 10 | [Proyectil](10%20-%20MVC%20Events%20Projectile) | Simulación animada del **tiro parabólico** con MVC y eventos. |
| 11 | [Curvas de Lissajous](11%20-%20Lissajous%20Curve) | Animación de **curvas de Lissajous** con controles para las frecuencias y el desfase. |
| 12 | [Ahorcado](12%20-%20Hangman) | El **ahorcado** con países en español, MVC, Canvas y Vite. |
| 13 | [Balatro](13%20-%20Balatro) | Juego de cartas basado en las **manos de póker**, con puntuación de fichas × multiplicador, MVC, Bulma y despliegue continuo. Ver abajo. |
| 14 | [Regla del trapecio](14%20-%20Trapezoidal%20Rule) | **Integración numérica** de una función escrita por el usuario, dibujando cada trapecio. |
| 15 | [Juego de plataformas](15%20-%20Platform%20Game%20with%20MVC%20in%20TypeScripts) | Proyecto final en grupo. Ver abajo. |

La práctica 6 no existe en la numeración de la asignatura. Cada práctica tiene su propio readme con la estructura, los comandos y la documentación generada.

## Proyectos destacados

### 🃏 Balatro (Práctica 13)

Juego de cartas en el que se reparten 8 cartas de una baraja francesa. Hay que seleccionar hasta 5 y jugar la mejor **mano de póker** posible, o descartarlas, hasta conseguir 300 fichas con 3 manos y 3 descartes. Las cartas se muestran con imágenes y la puntuación se calcula como fichas × multiplicador según la mano: pareja, escalera, color…
- **Diseño:** modelo, vista y controlador separados. La vista se divide en seis componentes: cabecera, jokers, objetivo, mano, vista previa de la puntuación y controles.
- **Tests:** 55 tests de Jest sobre las cartas, la baraja y el evaluador de manos.
- **Integración continua:** un workflow de GitHub Actions comprueba tipos, lint y tests, genera la documentación y despliega en GitHub Pages.

### 🎮 Juego de plataformas (Práctica 15)

Proyecto final en grupo, presentado en clase ([diapositivas](15%20-%20Platform%20Game%20with%20MVC%20in%20TypeScripts/slides/slides.pdf)). Es un juego de plataformas en 2D con **Canvas** y TypeScript:
- Gravedad, saltos, detección de colisiones y una vista que se desplaza con el jugador.
- Monedas, tres tipos de lava (horizontal, vertical y que gotea), vidas y varios niveles.
- Sprites animados y sonido.
- Arquitectura **MVC**, con los niveles definidos como mapas de texto.

## Compilación y ejecución

Cada práctica se ejecuta en local, sin depender de GitHub Pages. Desde su carpeta:

| Prácticas | Comando | Dirección |
|-----------|---------|-----------|
| 1, 8 | `npm install && npm start` | http://localhost:8080/ |
| 7 | `npm install && npm start` | http://localhost:8080/index/index.html |
| 9, 10, 11 | `npm install && npm start` | http://localhost:8080/public/index.html |
| 12 | `npm install && npm start` | http://localhost:5173/ |
| 13, 14 | `npm install && npm start` | La dirección que indica Vite |
| 15 | `npm install && npm start` | http://localhost:8080/ |
| 2, 3, 4, 5 | `node` y `npm test` | Programas de consola |

**Tecnologías:** TypeScript · JavaScript · Node.js · Express · HTML5 Canvas · CSS · Bulma · Vite · Jest · ESLint · TypeDoc · GitHub Actions · GitHub Pages
