# PAI Lab 4 — Introduction to TypeScript. TypeDoc

Simple **TypeScript** programs, exercises from the TypeScript track of [Exercism](https://exercism.org/tracks/typescript) and API documentation generated with **TypeDoc**. The assignment statement is in [`docs/p04_IntroToTS.md`](docs/p04_IntroToTS.md).

## Project structure

```
.
├── docs
│   └── p04_IntroToTS.md      # Assignment statement
├── src
│   ├── docs                  # Generated TypeDoc documentation
│   ├── execism               # Exercism TypeScript track
│   │   ├── acronym.ts
│   │   ├── all-your-base.ts
│   │   ├── bank-account.ts
│   │   ├── etl.ts
│   │   ├── hello-world.ts
│   │   ├── leap.ts
│   │   ├── line-up.ts
│   │   ├── nucleotide-count.ts
│   │   ├── resistor-color-duo.ts
│   │   ├── resistor-color-trio.ts
│   │   ├── resistor-color.ts
│   │   ├── reverse-string.ts
│   │   ├── rna-transcription.ts
│   │   ├── robot-name.ts
│   │   ├── robot-simulator.ts
│   │   ├── simple-cipher.ts
│   │   └── two-fer.ts
│   ├── collatz-pseudo-sequences.ts
│   ├── sum-of-fractions.ts
│   ├── the-most-frecuent-element.ts
│   └── the-sequence-of-collatz.ts
├── .npmrc                    # legacy-peer-deps (typedoc 0.23 peer range)
├── package.json
├── tsconfig.json
├── typedoc.json
└── readme.md
```

## Running a program

```bash
npm install
npm run build                                   # compiles to ./dist
echo "1 4 1" | node dist/src/sum-of-fractions.js  # 2.0833
```

## Documentation

```bash
npm run docs                                    # generates ./src/docs
```

Open [`src/docs/index.html`](src/docs/index.html) in the browser.

## Jutge problems

| File | Jutge problem |
|------|---------------|
| [`collatz-pseudo-sequences.ts`](src/collatz-pseudo-sequences.ts) | [Collatz pseudo-sequences](https://jutge.org/problems/P91173_en) |
| [`sum-of-fractions.ts`](src/sum-of-fractions.ts) | [Sum of fractions](https://jutge.org/problems/P76024_en) |
| [`the-most-frecuent-element.ts`](src/the-most-frecuent-element.ts) | [The most frequent element](https://jutge.org/problems/P66257_en) |
| [`the-sequence-of-collatz.ts`](src/the-sequence-of-collatz.ts) | [The sequence of Collatz](https://jutge.org/problems/P80660) |

## Exercism exercises

- [`acronym.ts`](src/execism/acronym.ts) — Acronym
- [`all-your-base.ts`](src/execism/all-your-base.ts) — All your base
- [`bank-account.ts`](src/execism/bank-account.ts) — Bank account
- [`etl.ts`](src/execism/etl.ts) — Etl
- [`hello-world.ts`](src/execism/hello-world.ts) — Hello world
- [`leap.ts`](src/execism/leap.ts) — Leap
- [`line-up.ts`](src/execism/line-up.ts) — Line up
- [`nucleotide-count.ts`](src/execism/nucleotide-count.ts) — Nucleotide count
- [`resistor-color-duo.ts`](src/execism/resistor-color-duo.ts) — Resistor color duo
- [`resistor-color-trio.ts`](src/execism/resistor-color-trio.ts) — Resistor color trio
- [`resistor-color.ts`](src/execism/resistor-color.ts) — Resistor color
- [`reverse-string.ts`](src/execism/reverse-string.ts) — Reverse string
- [`rna-transcription.ts`](src/execism/rna-transcription.ts) — Rna transcription
- [`robot-name.ts`](src/execism/robot-name.ts) — Robot name
- [`robot-simulator.ts`](src/execism/robot-simulator.ts) — Robot simulator
- [`simple-cipher.ts`](src/execism/simple-cipher.ts) — Simple cipher
- [`two-fer.ts`](src/execism/two-fer.ts) — Two fer
