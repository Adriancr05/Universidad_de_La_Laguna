# Práctica 3 - Entorno de desarrollo

## Objetivo

El objetivo de esta práctica es familiarizarse con el entorno de desarrollo en JavaScript, configurar una máquina virtual en el servicio IaaS de la Universidad de La Laguna, instalar las herramientas necesarias para el desarrollo con Node.js y JavaScript, y crear un proyecto básico que utilice el generador de analizadores sintácticos Jison para construir un pequeño analizador léxico y sintáctico. Se busca también comprender el flujo de trabajo con npm, la gestión de dependencias y la automatización de tareas mediante scripts.

## Desarrollo

### 1. Configuración de la máquina virtual en el IaaS

Se accedió al panel de administración de oVirt a través del sitio web del IaaS de la ULL (https://iaas.ull.es/). Usando las credenciales institucionales (usuario `aluXXX` y contraseña institucional), se ingresó al panel y se tomó posesión de una máquina virtual con la etiqueta `PL2526`, que cuenta con 1GB de memoria y una CPU. Desde el panel se obtuvo la dirección IP de la máquina y se accedió a ella mediante SSH con las credenciales por defecto (`usuario:usuario`), cambiando posteriormente la contraseña por seguridad. También se mostró la opción alternativa de consultar la IP desde la página web del IaaS.

### 2. Configuración de claves SSH y GitHub

Para autenticarse de forma segura en GitHub sin necesidad de introducir credenciales constantemente, se generó un par de claves SSH en el directorio `.ssh` utilizando el comando:

```bash
ssh-keygen -t ed25519 -C "aluXXX@ull.edu.es"
```

Se aceptaron las opciones por defecto presionando Enter en cada pregunta. A continuación, se lanzó el agente SSH y se añadió la clave privada:

```bash
eval "$(ssh-agent -s)"
ssh-add ~/.ssh/id_ed25519
```

Se mostró la clave pública generada con `cat ~/.ssh/id_ed25519.pub` y se agregó a GitHub en el menú Account Settings, sección SSH Keys. Finalmente, se verificó la conexión con:

```bash
ssh -T git@github.com
```

### 3. Instalación y configuración de Git

Se verificó que Git estuviera instalado en la máquina virtual mediante `git --version`. En caso contrario, se habría instalado con `sudo apt-get install git`. Se configuraron el nombre de usuario y el correo electrónico, y se estableció la rama inicial por defecto como `main`:

```bash
git config --global user.name "Nombre Apellido"
git config --global user.email "aluXXX@ull.edu.es"
git config --global init.defaultBranch main
```

### 4. Instalación de nvm y Node.js

Se comprobó si `nvm` (Node Version Manager) estaba instalado con `nvm --version`. Al no estarlo, se ejecutó el script de instalación proporcionado por el repositorio oficial:

```bash
curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.4/install.sh | bash
```

Después de reiniciar el intérprete de comandos con `bash`, se verificó la instalación mostrando la versión de nvm y la información del sistema gestor:

```bash
nvm --version
nvm info
```

Se mostró la lista de versiones disponibles con `nvm ls-remote` y se instalaron las versiones necesarias de Node.js:

```bash
nvm install --lts           # Última versión con soporte a largo plazo
nvm install v24.13.0        # Versión específica
nvm use --lts               # Usar la versión LTS
```

Se verificó la instalación con `node --version`.

### 5. Creación del proyecto JavaScript con Jison

Se creó un directorio `hello-jison` y se inicializó un proyecto Node.js:

```bash
mkdir hello-jison
cd hello-jison
npm init -y
```

La opción `-y` responde afirmativamente a todas las preguntas del asistente. Se instaló la dependencia `jison`:

```bash
npm i jison
```

Por defecto se instala la última versión publicada. Se comprobó que se actualizaron las dependencias en `package.json` y que se creó el directorio `node_modules`:

```bash
cat package.json
ls -ltr
```

Se crearon los directorios `src` y `dist`:

```bash
mkdir src
mkdir dist
```

Dentro de `src`, se definió un fichero `hello.jison` con la siguiente gramática:

```lex
%{
  // Código JavaScript que se inserta en el parser console.log("Parser Hello cargado");
%}

%lex
%%
"hello"         return 'HELLO';
<<EOF>>         return 'EOF';
.               return 'INVALID';
/lex

%start input
%token HELLO
%%
input
       : HELLO EOF
           {
           console.log("Hello, world!");
           }
       ;
```

A continuación, se generó el parser ejecutando:

```bash
npx jison src/hello.jison -o dist/parser.js
```

El comando `npx` ejecuta scripts de bibliotecas instaladas localmente en `node_modules/.bin`. Se comprobó que el parser se generó correctamente en el directorio `dist`:

```bash
ls -ltr dist
```

Se probó el parser desde el REPL (Read-Eval-Print Loop) de Node.js:

```bash
node
```

Una vez dentro del REPL:

```javascript
Parser = require("./dist/parser.js");
Parser.parse("hello");
```

Se observó el mensaje "Hello, world!" en la consola, confirmando el funcionamiento del analizador.

Posteriormente, se creó un fichero `src/index.js` para ejecutar el parser desde línea de comandos:

```javascript
#!/usr/bin/env node
const parse = require("../dist/parser.js").parse;

if (process.argv.length > 2) {
  console.log(parse(process.argv[2]));
  process.exit(0);
}
console.log(parse("hello"));
```

Se dieron permisos de ejecución al fichero y se probó con y sin argumentos:

```bash
chmod u+x src/index.js
./src/index.js
./src/index.js "hello"
```

### 6. Automatización con scripts npm

Se modificó el fichero `package.json` para incluir los siguientes scripts en la sección correspondiente:

```json
{
  "scripts": {
    "build": "jison src/hello.jison -o dist/parser.js",
    "start": "node src/index.js",
    "all": "npm run build && npm run start",
    "test": "node --test"
  }
}
```

Se ejecutaron correctamente cada uno de ellos:

```bash
npm run build
npm run start
npm run all
```

Se mostró la estructura del directorio `hello-jison` excluyendo `node_modules`:

```bash
tree -I 'node_modules'
```

### 7. Pruebas unitarias

Se creó un directorio `test` y dentro un fichero `false.test.js` con una prueba que fallaba intencionadamente:

```javascript
// Importar módulo de test y el módulo assert (nativos)
const test = require('node:test');
const assert = require('node:assert/strict');

// Definir una prueba que falla
test('Esta prueba falla', () => {
  assert.strictEqual(true, false);
});
```

Al ejecutar `npm run test`, la prueba falló como se esperaba. Posteriormente, se corrigió la condición modificando la línea del `assert` a `assert.strictEqual(true, true);` para que la prueba pase correctamente, verificando así el correcto funcionamiento del sistema de pruebas.

## Conclusión

La práctica permitió adquirir experiencia en la configuración completa de un entorno de desarrollo profesional para JavaScript, desde el acceso a una máquina virtual remota hasta la integración con GitHub. Se logró comprender el papel fundamental de herramientas como `nvm`, `npm`, y `git` en el flujo de trabajo actual, así como la importancia de la autenticación segura mediante claves SSH.

Además, se introdujo el concepto de análisis sintáctico mediante la herramienta Jison, que permite generar analizadores a partir de una gramática formal, un concepto clave en la construcción de compiladores y procesadores de lenguajes. La creación de un analizador simple que reconoce la palabra "hello" y produce un saludo demostró de manera práctica cómo funcionan los generadores de parsers.

La automatización mediante scripts en `package.json` facilitó la ejecución de tareas repetitivas como la generación del parser y la ejecución del programa, mejorando la productividad. La incorporación de pruebas unitarias con el módulo nativo `node:test` ayudó a verificar el correcto funcionamiento del código y a comprender la importancia de las pruebas en el desarrollo de software.

En conjunto, la práctica sienta las bases para abordar proyectos más complejos en el ámbito del desarrollo con JavaScript y el procesamiento de lenguajes, proporcionando una metodología de trabajo ordenada y profesional.
