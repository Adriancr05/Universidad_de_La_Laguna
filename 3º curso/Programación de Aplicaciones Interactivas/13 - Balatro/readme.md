# Practice 13 — Balatro

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 2026

---

## Description

Single Page Application (SPA) implementing a simplified version of the [Balatro](https://en.wikipedia.org/wiki/Balatro) card game in Vanilla TypeScript, following the MVC architectural pattern. The UI is styled with [Bulma CSS](https://bulma.io/) using the ULL characteristic violet colour scheme.

The player must accumulate at least **300 chips** before exhausting three hand plays to clear the *Small Blind* level.

---

## Gameplay

- **8 cards** are dealt from a standard shuffled 52-card deck.
- The player selects up to **5 cards** and either:
  - **Plays a hand** (`Play Hand`) — the best poker hand is recognised and scored.
  - **Discards** (`Discard`) — selected cards are replaced with new ones from the deck.
- Maximum **3 hand plays** and **3 discards** per level.
- Reaching **300 chips** clears the level (**win**); exhausting all hands without it means **game over**.

### Scoring

| Hand | Base Chips | Multiplier |
|------|:----------:|:----------:|
| High Card | 5 | ×1 |
| Pair | 10 | ×2 |
| Two Pair | 20 | ×2 |
| Three of a Kind | 30 | ×3 |
| Straight | 30 | ×4 |
| Flush | 35 | ×4 |
| Full House | 40 | ×4 |
| Four of a Kind | 60 | ×7 |
| Straight Flush | 100 | ×8 |

**Score = (base chips + sum of card chip values) × multiplier**

Card chip values: 2–9 → face value · 10/J/Q/K → 10 · A → 11

---

## Project Structure

```
.
├── .github
│   └── workflows
│       └── balatro_actions.yml             # GitHub Actions CI/CD pipeline
├── public
│   ├── docs                                # Generated TypeDoc documentation
│   └── assets
│       ├── img                             # Card, joker and planet images
│       └── styles
│           └── styles.css                  # Index page styles
├── src
│   ├── __tests__                           # Jest unit tests
│   │   ├── Card.test.ts
│   │   ├── Deck.test.ts
│   │   └── HandEvaluator.test.ts
│   ├── GameState.ts
│   ├── balatro.css                         # ULL purple theme overrides for Bulma
│   ├── balatro.html                        # Game HTML (empty body by design)
│   ├── main-balatro.ts                     # Entry point
│   ├── controller
│   │   └── BalatroController.ts            # Controller — wires model ↔ view
│   ├── model
│   │   ├── BalatroModel.ts                 # Main model — game state management
│   │   ├── Card.ts                         # Model sub-class — playing card
│   │   ├── Deck.ts                         # Model sub-class — 52-card deck
│   │   └── HandEvaluator.ts                # Model sub-class — poker hand evaluator
│   ├── uml                                 # UML class diagram page
│   │   ├── uml.css
│   │   ├── uml.html
│   │   └── uml.js
│   └── view
│       ├── BalatroView.ts                  # Main view — assembles all sub-renderers
│       ├── ControlsRenderer.ts             # View sub-class — Block 6: buttons
│       ├── HandRenderer.ts                 # View sub-class — Block 4: card images
│       ├── HeaderRenderer.ts               # View sub-class — Block 1: stats bar
│       ├── JokersRenderer.ts               # View sub-class — Block 2: jokers panel
│       ├── ScorePreviewRenderer.ts         # View sub-class — Block 5: score preview
│       └── ScoreRenderer.ts                # View sub-class — Block 3: score objective
├── index.html                              # Project landing page
├── .gitignore
├── LICENSE
├── tsconfig.json                           # TypeScript config (Vite build)
├── tsconfig.test.json                      # TypeScript config (Jest tests)
├── typedoc.json                            # TypeDoc config
├── vite.config.ts                          # Vite build config
├── eslint.config.mjs                       # ESLint flat config (typescript-eslint v7)
├── jest.config.cjs                         # Jest config (ts-jest)
├── p13_Events-Balatro.md
├── package-lock.json
├── package.json
└── readme.md
```

---

## Design Patterns

| Pattern | Where |
|---------|-------|
| **MVC** | `BalatroModel` manages game state; `BalatroView` builds the DOM and renders; `BalatroController` wires events between them. |
| **Composite** | `BalatroView` delegates to six sub-renderers (HeaderRenderer, JokersRenderer, …). |
| **Observer (implicit)** | View exposes callback setters; controller registers handlers. |
| **Single Responsibility** | Each class has exactly one reason to change. |

---

## Installation

```bash
npm install
```

## Development

```bash
npm start          # http://localhost:5173/25-26-pai-p13-balatro-Adriancr05/
```

## Build & Deploy

```bash
npm run build      # Type-check + Vite production build → ./dist
npm run docs       # Generate TypeDoc → ./public/docs (copied to ./dist/docs by the build)
npm run preview    # Preview the production build locally
```

## Quality Tools

```bash
npm test           # Run Jest unit tests
npm run lint       # ESLint with Google-style TypeScript rules
```

## GitHub Pages

The project is automatically deployed to [GitHub Pages](https://ull-esit-pai-2025-2026.github.io/25-26-pai-p13-balatro-Adriancr05/) by the `balatro_actions.yml` workflow on every push to `main`.  
Pipeline steps: **Type Check → Lint → Tests → TypeDoc → Build → Deploy**.

---

## References

- [Balatro — Wikipedia](https://en.wikipedia.org/wiki/Balatro)
- [Poker Hands](https://en.wikipedia.org/wiki/List_of_poker_hands)
- [Bulma CSS](https://bulma.io/)
- [TypeDoc](https://typedoc.org/)
- [typescript-eslint](https://typescript-eslint.io/)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
- [Google JavaScript Style Guide](https://google.github.io/styleguide/jsguide.html)
- [Jest](https://jestjs.io/)
- [Vite](https://vitejs.dev/)
