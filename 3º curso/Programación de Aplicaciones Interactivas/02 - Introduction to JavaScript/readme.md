# PAI Lab 2 — Introduction to JavaScript

Simple **JavaScript** programs run with **Node.js**, written following the Google JavaScript Style Guide. Each one solves a problem from the [Jutge](https://jutge.org) platform: it reads its input from the standard input and writes the answer to the standard output. The assignment statement is in [`docs/p02_IntroToJS.md`](docs/p02_IntroToJS.md).

## Project structure

```
.
├── docs
│   └── p02_IntroToJS.md      # Assignment statement
├── src                       # One program per Jutge problem
│   ├── add-one-second.js
│   ├── counting-a's-(1).js
│   ├── elements.js
│   ├── equal-to-the-last-one.js
│   ├── first-palindromic-numbers.js
│   ├── harmonic-numbers-(2).js
│   ├── how-many-seconds-are-they?.js
│   ├── integer-division-and-remainder-of-two-natural-numbers.js
│   ├── intervals-(1).js
│   ├── intervals-(2).js
│   ├── intervals-(3).js
│   ├── looking-for-an-a.js
│   ├── maximum-of-three-integer-numbers.js
│   ├── sum-of-digits.js
│   ├── the-sequence-of-collatz.js
│   └── triangle.js
├── package.json
└── readme.md
```

## Running a program

Each program reads from the standard input, so the input can be typed or piped:

```bash
echo "3 5 2" | node src/maximum-of-three-integer-numbers.js    # 5
node src/the-sequence-of-collatz.js                            # type the input, Ctrl+D to finish
```

## Programs

| File | Jutge problem |
|------|---------------|
| [`add-one-second.js`](src/add-one-second.js) | [Add one second](https://jutge.org/problems/P70955) |
| [`counting-a's-(1).js`](src/counting-a's-%281%29.js) | [Counting a's (1)](https://jutge.org/problems/P97969) |
| [`elements.js`](src/elements.js) | [Elements](https://jutge.org/problems/P51352) |
| [`equal-to-the-last-one.js`](src/equal-to-the-last-one.js) | [Equal to the last one](https://jutge.org/problems/P14130_en) |
| [`first-palindromic-numbers.js`](src/first-palindromic-numbers.js) | [First palindromic numbers](https://jutge.org/problems/P12848_en) |
| [`harmonic-numbers-(2).js`](src/harmonic-numbers-%282%29.js) | [Harmonic numbers (2)](https://jutge.org/problems/P75149) |
| [`how-many-seconds-are-they?.js`](src/how-many-seconds-are-they%3F.js) | How many seconds are they? |
| [`integer-division-and-remainder-of-two-natural-numbers.js`](src/integer-division-and-remainder-of-two-natural-numbers.js) | [Integer division and remainder of two natural numbers](https://jutge.org/problems/P48107_en) |
| [`intervals-(1).js`](src/intervals-%281%29.js) | [Intervals (1)](https://jutge.org/problems/P51126) |
| [`intervals-(2).js`](src/intervals-%282%29.js) | [Intervals (2)](https://jutge.org/problems/P56559_en) |
| [`intervals-(3).js`](src/intervals-%283%29.js) | [Intervals (3)](https://jutge.org/problems/P89265_en) |
| [`looking-for-an-a.js`](src/looking-for-an-a.js) | Looking for an a |
| [`maximum-of-three-integer-numbers.js`](src/maximum-of-three-integer-numbers.js) | [Maximum of three integer numbers](https://jutge.org/problems/P90615) |
| [`sum-of-digits.js`](src/sum-of-digits.js) | [Sum of digits](https://jutge.org/problems/P33839) |
| [`the-sequence-of-collatz.js`](src/the-sequence-of-collatz.js) | [The sequence of Collatz](https://jutge.org/problems/P80660) |
| [`triangle.js`](src/triangle.js) | [Triangle](https://jutge.org/problems/P29973) |
