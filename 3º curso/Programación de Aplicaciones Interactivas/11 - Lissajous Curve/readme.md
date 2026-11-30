# Assignment 11 - Lissajous Curves

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 2026

---

## Description

Single Page Application (SPA) that animates [Lissajous curves](https://es.wikipedia.org/wiki/Curva_de_Lissajous) in a web browser using the Canvas 2D API and TypeScript.

Lissajous curves describe the trajectory of a point undergoing two perpendicular simple harmonic oscillations:

```
x(t) = sin(a·t + δ)
y(t) = sin(b·t)
```

The shape depends exclusively on the frequency ratio `a/b` and the phase offset `δ`. When the ratio is rational the curve is closed; when irrational it is open and dense in the unit square.

The application displays:
- A full-screen canvas where the Lissajous curve is animated in real time using `requestAnimationFrame`.
- A ghost of the complete closed curve drawn faintly behind the animated trace.
- A moving dot at the current position with a glow effect.
- A control panel (right column) with sliders and number inputs for all parameters.
- Preset buttons for common frequency ratios (circle, 3:2, 5:4, 2:3, 3:1, 5:3).
- Play/Pause and Reset controls.
- An informational section explaining the mathematics of Lissajous curves with reference links.

## Project Structure

```
.
├── docs
│   └── p11_Events-Lissajous.md         ← Assignment statement
├── public
│   ├── index.css                       ← Index styles
│   └── index.html                      ← Navigation index
├── scripts
│   └── dev-server.js                   ← Simple HTTP dev server
├── src
│   ├── LissajousModel.ts               ← MVC Model: parameters and curve computation
│   ├── LissajousView.ts                ← MVC View: canvas rendering & animation loop
│   ├── LissajousController.ts          ← MVC Controller: DOM events → model/view
│   ├── main.ts                         ← Entry point
│   ├── lissajous.css                   ← Page styles
│   ├── lissajous.html                  ← Main application page
│   ├── docs                            ← TypeDoc generated documentation
│   │   ├── index.html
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
| **MVC** | `LissajousModel` holds all curve parameters and computes points; `LissajousView` owns the canvas and the `requestAnimationFrame` animation loop; `LissajousController` wires DOM events to model updates and view refreshes. |
| **Single Responsibility** | Each class has exactly one reason to change: `LissajousModel` only knows about Lissajous mathematics; `LissajousView` only knows how to render on a canvas; `LissajousController` only knows how to translate user actions into model/view calls. |
| **Observer (implicit)** | The controller listens to DOM events and delegates to model and view, keeping model and view fully decoupled from each other. |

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
| Lissajous Curves | [`http://localhost:8080/src/lissajous.html`](http://localhost:8080/src/lissajous.html) |
| UML Diagram | [`http://localhost:8080/src/uml/uml.html`](http://localhost:8080/src/uml/uml.html) |
| Documentation | [`http://localhost:8080/src/docs/index.html`](http://localhost:8080/src/docs/index.html) |

## References

- [Lissajous curves — Wikipedia (ES)](https://es.wikipedia.org/wiki/Curva_de_Lissajous)
- [Interactive Lissajous demo — academo.org](https://academo.org/demos/lissajous-curves/)
- [History of Lissajous curves — epsilones.com](https://www.epsilones.com/paginas/articulos/articulos-005-lissajous.html)
- [Understanding MVC with TypeScript](https://medium.com/@alessandro.traversi/understanding-the-mvc-pattern-with-typescript-an-in-depth-analysis-5a5d6f2d61a4)
- [JavaScript animations — javascript.info](https://javascript.info/js-animation)
- [Basic animations — MDN](https://developer.mozilla.org/es/docs/Web/API/Canvas_API/Tutorial/Basic_animations)
- [requestAnimationFrame — MDN](https://developer.mozilla.org/es/docs/Web/API/Window/requestAnimationFrame)
- [Canvas API — MDN](https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API)
- [TypeDoc](https://typedoc.org/)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
- [ESLint](https://eslint.org/)
- [JSDoc](https://jsdoc.app/)
