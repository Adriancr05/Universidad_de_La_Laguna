# Shapes

## Structure

```
.
├── ...
├── docs/
│   ├── index.html
│   └── ...
├── index/
│   ├── index.html
│   └── style.css
├── dist
│   ├── circle.js
│   ├── rectangle.js
│   ├── shape.js
│   ├── square.js
│   ├── triangle.js
│   └── view.js
└── src
    ├── circle.ts
    ├── rectangle.ts
    ├── shapes.css
    ├── shapes.html
    ├── shape.ts
    ├── square.ts
    ├── __tests__
    │   ├── circle.test.ts
    │   ├── rectangle.test.ts
    │   ├── square.test.ts
    │   └── triangle.test.ts
    ├── triangle.ts
    └── view.ts
```

## Execution

The page loads its code as ES modules, so it has to be served over HTTP (opening the file directly does not work):

```bash
npm install
npm start          # compiles to ./dist and serves the project at http://localhost:8080
```

- Index: [http://localhost:8080/index/index.html](http://localhost:8080/index/index.html)
- Figures: [http://localhost:8080/src/shapes.html](http://localhost:8080/src/shapes.html)

## Documentation

```
docs/index.html
```