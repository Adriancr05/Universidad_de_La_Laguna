# Assignment 12 - Hangman

**Subject:** Programación de Aplicaciones Interactivas (PAI)  
**University:** Universidad de La Laguna  
**Author:** Adrián Castro Rodríguez  
**Academic year:** 2025 – 2026

---

## Description

Single Page Application (SPA) that implements the classic [Hangman](https://es.wikipedia.org/wiki/Ahorcado_(juego)) word-guessing game in Vanilla TypeScript, using the Canvas 2D API for the gallows drawing and the MVC architectural pattern.

The player must guess a secret country name (in Spanish) letter by letter before completing the hangman drawing. The game allows up to 6 wrong guesses.

## Project Structure

```
.
├── index.html               # Landing page
├── public
│   ├── index.css
│   └── docs                 # Generated TypeDoc documentation
├── src
│   ├── HangmanModel.ts
│   ├── HangmanView.ts
│   ├── HangmanController.ts
│   ├── main.ts
│   ├── hangman.html
│   ├── hangman.css
│   └── uml
│       ├── uml.css
│       ├── uml.html
│       └── uml.js
├── package.json
├── tsconfig.json
├── typedoc.json
└── vite.config.ts
```

## Design Patterns Used

| Pattern | Where |
|---------|-------|
| **MVC** | `HangmanModel` manages game state; `HangmanView` builds the DOM and renders; `HangmanController` wires events to model/view calls. |
| **Single Responsibility** | Each class has one reason to change. |
| **Observer (implicit)** | View exposes callback setters; controller registers handlers. |

## Installation

```bash
npm install
```

## Usage

```bash
npm start          # Vite dev server at http://localhost:5173
npm run docs       # generate TypeDoc documentation → ./public/docs
npm run build      # type-check + production build → ./dist
npm run preview    # serve the production build locally
```

## References

- [Ahorcado — Wikipedia (ES)](https://es.wikipedia.org/wiki/Ahorcado_(juego))
- [Bulma CSS](https://bulma.io/)
- [Canvas API — MDN](https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API)
- [TypeDoc](https://typedoc.org/)
- [Google TypeScript Style Guide](https://google.github.io/styleguide/tsguide.html)
