# Tic Tac Toe & The Problem of the N-Queens

## Structure

```
.
├── docs/                     # Generated TypeDoc documentation
│   ├── index.html
│   └── ...
├── statement/                # Assignment statements
├── TicTacToe/
│   └── src/
│       ├── TicTacToe.ts
│       ├── mainTicTacToe.ts
│       └── __tests__/
│           └── TicTacToe.test.ts
├── Queens/
│   └── src/
│       ├── ChessBoard.ts
│       ├── Queens.ts
│       └── __tests__/
│           └── ChessBoard.test.ts
├── package.json
├── tsconfig.json
└── typedoc.json
```

## Run tests

```
# Tic Tac Toe tests
cd TicTacToe/
npm install
npm test

# N-Queens Problem
cd Queens/
npm install
npm test
```

## Documentation

```
npx typedoc        # generates ./docs
```

Open [`docs/index.html`](docs/index.html) in the browser.