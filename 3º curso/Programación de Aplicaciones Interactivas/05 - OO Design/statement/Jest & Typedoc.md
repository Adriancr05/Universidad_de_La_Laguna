# Jest & Typedoc

### Paso 1: Preparar el proyecto

```bash
npm init -y
```

### Paso 2: Instalar dependencias necesarias

```bash
npm install --save-dev jest typescript ts-jest @types/jest ts-node
```

### Paso 3: Configurar TypeScript

Genera el archivo `tsconfig.json`:

```bash
npx tsc --init
```

Edita el archivo generado con esta configuración básica:

```json
{
  "compilerOptions": {
    "target": "es6",
    "module": "commonjs",
    "strict": true,
    "esModuleInterop": true,
    "skipLibCheck": true,
    "forceConsistentCasingInFileNames": true,
    "outDir": "./dist",
    "rootDir": "./src",
    "allowImportingTsExtensions": true,
    "noEmit": true
  },
  "include": ["src/**/*"],
  "exclude": ["node_modules", "**/*.test.ts"]
}
```

### Paso 4: Configurar Jest

Genera la configuración de Jest automáticamente :

```bash
npx ts-jest config:init
```

Esto creará un archivo `jest.config.js`

```javascript
const { createDefaultPreset } = require("ts-jest");

const tsJestTransformCfg = createDefaultPreset().transform;

module.exports = {
  preset: 'ts-jest',
  testEnvironment: 'node',
  testMatch: ['**/?(*.)+(spec|test).ts'],
  moduleFileExtensions: ['ts', 'js', 'json'],
};
```

### Paso 5: Modificar `packeage.jason`

```jason
  "scripts": {
    "test": "jest",
    "test:watch": "jest --watch",
    "test:cov": "jest --coverage",
    "build": "tsc"
  },
```

### Paso 6: Typedoc

```
npm install --save-dev typedoc
```

`typedoc.json`:
```
{
  "entryPoints": [
    "src/first_projects.ts",
    "src/second_projects.ts",
    "src/third_projects.ts"
  ],
  "out": "./docs"
}
```

### Estructura de carpetas recomendada

```
mi-proyecto-jest/
├── src/
│   ├── index.ts
│   └── __tests__/
│       └── index.test.ts
├── node_modules/
├── package.json
├── tsconfig.json
└── jest.config.js
```
