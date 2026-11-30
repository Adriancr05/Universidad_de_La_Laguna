# Assignment 10 - Projectile Trajectory

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 2026

---

## Description

Single Page Application (SPA) that simulates the parabolic trajectory of a projectile fired from a given height with a configurable initial speed and launch angle, using the Canvas 2D API and TypeScript.

The application displays:
- A main canvas where the projectile's trajectory is animated in real time using `requestAnimationFrame`.
- A cannon arrow drawn at the launch origin, oriented to match the launch angle.
- An information panel that shows flight time, horizontal distance and maximum height once the projectile lands.
- A control panel with input fields for initial height, speed and angle, a launch button, and a checkbox to toggle trajectory drawing.
- Multiple trajectories drawn in different colours that accumulate on the canvas across successive launches.

The physics model follows ideal projectile motion (no air resistance, uniform gravity).

## Project Structure

```
.
├── docs
│   └── p10_ProjectileAnimation.md      ← Assignment statement
├── public
│   ├── index.css                       ← Index styles
│   └── index.html                      ← Navigation index
├── scripts
│   └── dev-server.js                   ← Simple HTTP dev server
├── src
│   ├── AxesRenderer.ts                 ← Axes, grid, ticks, labels
│   ├── CannonRenderer.ts               ← Cannon arrow rendering
│   ├── Projectile.ts                   ← Projectile entity & Point2D type
│   ├── ProjectileController.ts         ← MVC controller
│   ├── ProjectileModel.ts              ← Physics model & launch data
│   ├── ProjectileView.ts               ← Canvas rendering & animation loop
│   ├── main.ts                         ← Entry point
│   ├── projectile.css                  ← Page styles
│   ├── projectile.html                 ← Main application page
│   ├── docs                            ← TypeDoc generated documentation
│   │   └── ...
│   └── uml                             ← UML class diagram
│       ├── uml.css
│       ├── uml.html
│       └── uml.js
├── license
├── package.json
├── package-lock.json
├── readme.md
├── tsconfig.json
└── typedoc.json
```

## Design Patterns Used

| Pattern | Where |
|---------|-------|
| **MVC** | `ProjectileModel` holds physics state and launch data; `ProjectileView` owns both canvases and the animation loop; `ProjectileController` wires user events to model updates and view refreshes. |
| **Single Responsibility** | Each class has exactly one reason to change: `AxesRenderer` only draws axes and grid; `CannonRenderer` only draws the cannon arrow; `Projectile` only encapsulates kinematic state. |
| **Observer (implicit)** | The controller listens to DOM events and calls view/model methods, keeping model and view fully decoupled from each other. |

## UML Class Diagram

See the [`UML class diagram`](http://localhost:8080/src/uml/uml.html) (with the server running).

## Installation

```bash
npm install
```

## Usage

### Build (TypeScript → JavaScript)
```bash
npm run build          # one-shot
npm run build:watch    # watch mode
```

### Development Server
```bash
npm run server
# → http://localhost:8080
```

### Run Both Together
```bash
npm run dev
```

### Documentation (TypeDoc)
```bash
npm run docs
# output in ./src/docs/
```

## Local URLs (`npm start`)

| Page | URL |
|------|-----|
| Index | [`http://localhost:8080/public/index.html`](http://localhost:8080/public/index.html) |
| Projectile Trajectory | [`http://localhost:8080/src/projectile.html`](http://localhost:8080/src/projectile.html) |
| UML Diagram | [`http://localhost:8080/src/uml/uml.html`](http://localhost:8080/src/uml/uml.html) |
| Documentation | [`http://localhost:8080/src/docs/index.html`](http://localhost:8080/src/docs/index.html) |

## References

- [JavaScript animations](https://javascript.info/js-animation)
- [Basic animations — MDN](https://developer.mozilla.org/es/docs/Web/API/Canvas_API/Tutorial/Basic_animations)
- [Anatomy of a video game — MDN](https://developer.mozilla.org/es/docs/Games/Anatomy)
- [Projectile motion (LibreTexts)](https://espanol.libretexts.org/Bookshelves/Fisica/Libro%3A_Fisica_(sin_limites)/3%3A_Cinem%C3%A1tica_bidimensional/3.3%3A_Movimiento_del_proyectil)
- [TypeScript Tutorial](https://www.typescripttutorial.net/)
- [TypeDoc](https://typedoc.org/)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
- [Jest](https://jestjs.io/)
- [ESLint](https://eslint.org/)
- [Canvas API — MDN](https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API)
- [requestAnimationFrame — MDN](https://developer.mozilla.org/es/docs/Web/API/Window/requestAnimationFrame)
- [Animated Projectile Motion (Wolfram)](https://demonstrations.wolfram.com/AnimatedProjectileMotion/)
