# Practice 9 - Canvas API 2: Function Rendering

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 20256 

---

## Description

Web application that renders mathematical functions on an HTML `<canvas>` element using the Canvas 2D API and TypeScript.

The plotter displays:
- Cartesian coordinate axes with tick marks, numeric labels and a background grid.
- The curve of any `Function` implementation sampled at 1 000 points.
- A legend showing the function formula.
- An input field that lets the user type any expression (e.g. `sin(x)`, `exp(x)`, `sqrt(x)`, `x^2 - 3`) parsed at runtime by **mathjs**.

## Project Structure

```
.
├── docs
│   └── p09_Canvas-FunctionRendering.md ← Assignment statement
├── public
│   ├── index.css                       ← Index styles
│   └── index.html                      ← Navigation index
├── scripts/
│   └── dev-server.js                   ← Simple HTTP dev server
├── src
│   ├── Exercise_1-Function_Rendering
│   │   ├── axis_renderer.ts            ← Axes, grid, ticks, labels
│   │   ├── function_plotter.ts         ← Orchestrator facade
│   │   ├── function_renderer.ts        ← Curve + legend rendering
│   │   ├── function_rendering.css      ← Entry point
│   │   ├── function_rendering.html     ← Main exercise page
│   │   ├── function.ts                 ← Function interface
│   │   ├── harcoded_function.ts        ← Hardwired function implementation
│   │   ├── main.ts                     ← Page styles
│   │   ├── user_function.ts            ← mathjs-backed user-input function
│   │   └── viewport.ts                 ← World ↔ canvas coordinate mapping
│   └── home-work
│       ├── docs
│       │   ├── index.html              ← Documentation
│       │   └── ...
│       └── uml                         ← UML class diagram
│           ├── uml.css
│           ├── uml.html
│           └── uml.png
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
| **Strategy** | `Function` interface — `HardcodedFunction` and `UserFunction` are interchangeable strategies consumed by `FunctionRenderer`. |
| **Facade** | `FunctionPlotter` provides a single simple API over `AxisRenderer` + `FunctionRenderer` + `Viewport`. |
| **Single Responsibility** | Each class has exactly one reason to change: `Viewport` only handles coordinate mapping; `AxisRenderer` only draws axes; `FunctionRenderer` only draws curves. |

## UML class diagram

See the [`UML class diadram`](http://localhost:8080/src/home-work/uml/uml.html) (with the server running).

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
# output in ./src/home-work/docs/  — link it from index.html
```

## Local URLs (`npm start`)

| Page | URL |
|------|-----|
| Index | [`http://localhost:8080/public/index.html`](http://localhost:8080/public/index.html) |
| Function Renderer | [`http://localhost:8080/src/Exercise_1-Function_Rendering/function_rendering.html`](http://localhost:8080/src/Exercise_1-Function_Rendering/function_rendering.html) |
| UML Diagram | [`http://localhost:8080/src/home-work/uml/uml.html`](http://localhost:8080/src/home-work/uml/uml.html) |
| Documentation | [`http://localhost:8080/src/home-work/docs/index.html`](http://localhost:8080/src/home-work/docs/index.html) |

## References

- [TypeScript Tutorial](https://www.typescripttutorial.net/)
- [TypeDoc](https://typedoc.org/)
- [mathjs Expression Parser](https://mathjs.org/docs/expressions/parsing.html)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
- [Jest](https://jestjs.io/)
- [ESLint](https://eslint.org/)
- [Canvas API — MDN](https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API)
- [GeoGebra reference app](https://www.geogebra.org/m/BTC45Jzp)
