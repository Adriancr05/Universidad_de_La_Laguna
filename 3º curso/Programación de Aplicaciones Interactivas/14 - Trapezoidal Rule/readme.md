# PAI P14 — Trapezoidal Rule Calculator

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 2026

---

## Description

Single-page application (SPA) that computes the approximate area under a user-supplied mathematical curve using the **trapezoidal rule** (numerical integration). The computation is visualised in an HTML canvas: the function curve and each individual trapezoid are drawn in real time after every *Update*.

The application is implemented in **TypeScript** following the **Model-View-Controller (MVC)** architectural pattern and styled with the **Bulma** CSS framework.

---

## Running locally

```bash
npm install
npm start          # http://localhost:5173/25-26-pai-p14-trapezoidalrule-Adriancr05/
```

| Page | Path |
|------|------|
| Landing index | `/` |
| Integral SPA | `/src/integral.html` |
| UML diagram | `/src/uml/uml.html` |
| TypeDoc docs | `/docs/index.html` |

---

## Project Structure

```
.
├── .github/workflows/integral_actions.yml   # CI/CD pipeline
├── index.html                               # Landing page
├── src/
│   ├── integral.html                        # SPA entry point
│   ├── integral.css                         # Application styles (dark + green theme)
│   ├── main-integral.ts                     # Bootstrap
│   ├── IntegralState.ts                     # Shared state interfaces
│   ├── controller/
│   │   └── IntegralController.ts            # Controller — wires model ↔ view
│   ├── model/
│   │   └── IntegralModel.ts                 # Model — expression evaluation & trapezoids
│   ├── view/
│   │   ├── IntegralView.ts                  # Main view — assembles sub-renderers
│   │   ├── CanvasRenderer.ts                # View sub-class — canvas drawing
│   │   ├── ControlsRenderer.ts              # View sub-class — input form panel
│   │   └── ResultRenderer.ts               # View sub-class — result text area
│   ├── __tests__/
│   │   └── IntegralModel.test.ts            # Jest unit tests
│   └── uml/
│       └── uml.html                         # UML class diagram page
├── public/assets/styles/styles.css
├── package.json
├── vite.config.ts
├── tsconfig.json
├── tsconfig.test.json
├── jest.config.cjs
├── eslint.config.mjs
└── typedoc.json
```

---

## Design Patterns

| Pattern | Where |
|---------|-------|
| **MVC** | `IntegralModel` computes the integral; `IntegralView` renders the DOM; `IntegralController` mediates between them. |
| **Composite** | `IntegralView` delegates to three sub-renderers (ControlsRenderer, CanvasRenderer, ResultRenderer). |
| **Observer (implicit)** | View exposes `setOnUpdate`; controller registers the handler. |
| **Single Responsibility** | Each class has exactly one reason to change. |

---

## Prerequisites

- **Node.js** ≥ 20
- **npm** ≥ 9

---

## Installation

```bash
npm install
```

## Development

```bash
npm start          # Start Vite dev server (opens index.html)
```

## Build & Deploy

```bash
npm run build      # Type-check + Vite production build → ./dist
npm run docs       # Generate TypeDoc → ./public/docs (copied to ./dist/docs by the build)
npm run preview    # Preview the production build locally
```

## Quality Tools

```bash
npm test           # Run Jest unit tests (ts-jest)
npm run lint       # ESLint with Google-style TypeScript rules
npx tsc --noEmit   # Type-check without emitting
```

## GitHub Pages

The project is automatically deployed to GitHub Pages by `integral_actions.yml` on every push to `main`.

Pipeline stages: **Type Check → Lint → Tests → TypeDoc → Build → Deploy**.

---

## Mathematical Background

The **trapezoidal rule** approximates a definite integral over [a, b] with n subintervals:

```
∫_a^b f(x)dx ≈ (h/2) · [f(x_0) + 2f(x_1) + ... + 2f(x_{n-1}) + f(x_n)]
```

where h = (b − a) / n. The approximation improves as n increases (it is exact for linear functions).

---

## References

- [Trapezoidal Rule — Wikipedia](https://en.wikipedia.org/wiki/Trapezoidal_rule)
- [Reference application](https://academo.org/demos/trapezoidal-rule-calculator/)
- [mathjs](https://mathjs.org/)
- [Bulma CSS](https://bulma.io/)
- [TypeDoc](https://typedoc.org/)
- [typescript-eslint](https://typescript-eslint.io/)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
- [Google JavaScript Style Guide](https://google.github.io/styleguide/jsguide.html)
- [Jest](https://jestjs.io/)
- [Vite](https://vitejs.dev/)
