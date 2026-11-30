# 3º curso · Grado en Ingeniería Informática

**Universidad de La Laguna · Curso 2025/2026**

> 🇨🇿 **El primer cuatrimestre lo cursé de Erasmus+ en la [Universidad de Hradec Králové](https://www.uhk.cz/en) (República Checa).** Esas seis asignaturas se impartieron en inglés y sus readmes están en inglés. El segundo cuatrimestre lo hice en la Universidad de La Laguna.

El tercer curso tiene dos partes muy distintas:
- **En Hradec Králové:** asignaturas de ingeniería del software con una visión más profesional. Gestión de proyectos, modelado de objetos, bases de datos con SQL Server, aplicaciones de escritorio en **C#** y tecnologías como **WebAssembly** y **APIs REST**, además del diseño de **sistemas multiagente**.
- **De vuelta en La Laguna:** el **itinerario de Computación**. Diseño y análisis de algoritmos y metaheurísticas, inteligencia artificial con incertidumbre y procesamiento del lenguaje natural, construcción de un **compilador** completo, **aplicaciones web interactivas** en TypeScript y minería de datos.

Cada carpeta tiene su propio readme con el temario de la guía docente y una descripción de lo que hice.

## Asignaturas

| 1er cuatrimestre · Erasmus+ en la UHK 🇨🇿 | 2º cuatrimestre · ULL |
|------------------------------------------|-----------------------|
| [Advanced Technology and Technics in Programming](Advanced%20Technology%20and%20Technics%20in%20Programming) · 6 ECTS | [Diseño y Análisis de Algoritmos](Diseño%20y%20Análisis%20de%20Algoritmos) · 6 ECTS |
| [Autonomous Systems](Autonomous%20Systems) · 5 ECTS | [Inteligencia Artificial Avanzada](Inteligencia%20Artificial%20Avanzada) · 6 ECTS |
| [Database Systems I](Database%20Systems%20I) · 6 ECTS | [Procesadores de Lenguajes](Procesadores%20de%20Lenguajes) · 6 ECTS |
| [Introduction to Object Modelling](Introduction%20to%20Object%20Modelling) · 5 ECTS | [Programación de Aplicaciones Interactivas](Programación%20de%20Aplicaciones%20Interactivas) · 6 ECTS |
| [Programming II](Programming%20II) · 6 ECTS | [Tratamiento Inteligente de Datos](Tratamiento%20Inteligente%20de%20Datos) · 6 ECTS |
| [Project Management](Project%20Management) · 5 ECTS | |

En total, 33 ECTS en la Universidad de Hradec Králové y 30 ECTS en la Universidad de La Laguna.

## 📦 Repositorios independientes

Algunos proyectos del curso tienen su propio repositorio, con una versión más pulida y su despliegue:

| Proyecto | Asignatura | Repositorio |
|----------|------------|-------------|
| **MS-CFLP-CI**: voraz, GRASP y GVNS con Reinforcement Learning para localización de instalaciones | Diseño y Análisis de Algoritmos | [Adriancr05/MS-CFLP-CI](https://github.com/Adriancr05/MS-CFLP-CI) |
| **Proyectos MVC en TypeScript**: representación de funciones, proyectil, ahorcado, curvas de Lissajous, regla del trapecio y Balatro | Programación de Aplicaciones Interactivas | [Adriancr05/MVC_Projects_in_TypeScript](https://github.com/Adriancr05/MVC_Projects_in_TypeScript) · [demo](https://adriancr05.github.io/MVC_Projects_in_TypeScript/) |
| **Juego de plataformas MVC** en TypeScript | Programación de Aplicaciones Interactivas | [Adriancr05/MVC_Platform_Game_in_TypeScript](https://github.com/Adriancr05/MVC_Platform_Game_in_TypeScript) · [demo](https://adriancr05.github.io/MVC_Platform_Game_in_TypeScript/) |

## ⭐ Proyectos destacados

### 🐉 Compilador para el lenguaje Drago · [Procesadores de Lenguajes](Procesadores%20de%20Lenguajes)

`drg2js` es un compilador completo para **Drago**, un lenguaje imperativo basado en el del *Dragon Book*, construido en cinco prácticas. Cada una añade una fase:
1. Analizadores léxico y sintáctico generados con **Jison**, que producen un AST de Babel.
2. Generación de JavaScript con **source maps**, para que los errores apunten a la línea del programa Drago.
3. **Análisis de ámbito** con tablas de símbolos anidadas.
4. **Comprobación de tipos**.
5. Generación de **LLVM IR**.

Cada fase tiene su batería de tests con Jest.

### 🏭 Metaheurísticas para localización de instalaciones · [Diseño y Análisis de Algoritmos](Diseño%20y%20Análisis%20de%20Algoritmos) · [Repositorio](https://github.com/Adriancr05/MS-CFLP-CI)

Hay que decidir qué instalaciones abrir y cómo repartir la demanda de los clientes, con capacidades limitadas y pares de clientes que no pueden compartir instalación. Se comparan tres algoritmos en C++:

| Algoritmo | Distancia al óptimo conocido |
|-----------|-----------------------------:|
| Voraz | 23 %-36 % |
| GRASP con RVND | 15 %-25 % |
| **GVNS con Reinforcement Learning** | **3 %-9 %** |

El GVNS aprende durante la búsqueda qué entorno mejora más a menudo. La asignatura incluye además un simulador de la **máquina RAM**, divide y vencerás con el patrón plantilla, programación dinámica con una *Factory* configurable por JSON y **ramificación y poda** para el *Maximum Diversity Problem*.

### 🎮 Juego de plataformas y aplicaciones MVC · [Programación de Aplicaciones Interactivas](Programación%20de%20Aplicaciones%20Interactivas) · [Repositorio del juego](https://github.com/Adriancr05/MVC_Platform_Game_in_TypeScript) · [Repositorio de proyectos MVC](https://github.com/Adriancr05/MVC_Projects_in_TypeScript)

**Juego de plataformas en 2D**, proyecto final en grupo, con **Canvas** y TypeScript:
- Gravedad, colisiones y una vista que sigue al jugador.
- Monedas, lava y vidas.
- Sprites animados y sonido.
- Arquitectura **MVC**.

Antes, una serie de aplicaciones de una sola página con el mismo patrón: tiro parabólico, curvas de Lissajous, ahorcado, integración por la regla del trapecio y un juego de cartas basado en el póker. Todas se prueban con Jest y se despliegan con **Vite** y **GitHub Actions**.

### 🎤 Poesía o rap: clasificación de textos con redes neuronales · [Inteligencia Artificial Avanzada](Inteligencia%20Artificial%20Avanzada)

Clasificador de textos en **PyTorch** con tres arquitecturas:

| Modelo | Exactitud en test |
|--------|------------------:|
| Red de Bengio | 97,4 % |
| Red recurrente | 93,4 % |
| **Transformer** | **98,1 %** |

La asignatura recorre antes las **redes bayesianas** y de decisión con GeNIe, los modelos de lenguaje de **n-gramas** y los **embeddings** con Word2Vec.

### 🧮 Calculadora científica en WebAssembly · [Advanced Technology and Technics in Programming](Advanced%20Technology%20and%20Technics%20in%20Programming)

Motor de cálculo en **C++** compilado a **WebAssembly** con Emscripten, que se ejecuta en el navegador:
1. Un analizador léxico.
2. El algoritmo **Shunting Yard** para pasar a notación polaca inversa.
3. Un evaluador con pila, que admite funciones con varios argumentos.

En la misma asignatura se hizo una **API REST** con FastAPI.

### 🌱 Jardín autónomo como sistema multiagente · [Autonomous Systems](Autonomous%20Systems)

Análisis y diseño, en pareja, de un sistema multiagente que cuida un jardín de forma autónoma. Se hizo un estado del arte y la descripción **PEAS** de cada agente, siguiendo el protocolo **ODD+D**. Después se modeló en **AML** (*Agent Modeling Language*): diagramas de entidades, de sociedad y de servicios.

### 🗄️ Bases de datos y aplicaciones de escritorio · [Database Systems I](Database%20Systems%20I) · [Programming II](Programming%20II)

Diseño completo de una base de datos para una empresa de limpieza:
- Modelo **entidad-relación**.
- Transformación al modelo relacional.
- Implementación en **SQL Server** con vistas.

En C# se hicieron dos aplicaciones **Windows Forms**: un editor de figuras que guarda en JSON y una aplicación bancaria con transferencias entre cuentas.

### 📊 Minería de datos y aprendizaje cuántico · [Tratamiento Inteligente de Datos](Tratamiento%20Inteligente%20de%20Datos)

Clasificación, regresión y agrupamiento con técnicas clásicas en **R** y **Python**:
- Árboles de decisión y Naive Bayes.
- k-means y detección de anomalías con la distancia de Mahalanobis.

Después, redes neuronales para reconocer dígitos manuscritos (98 % de acierto) y una comparación entre un clasificador **cuántico** con Qiskit y uno clásico.

## Tecnologías del curso

| Área | Herramientas |
|------|--------------|
| Programación | C++17/20 · C# · .NET · Windows Forms · TypeScript · JavaScript · Python · R · Make · CMake |
| Web | Node.js · Express · Vite · HTML5 Canvas · Bulma · WebAssembly · Emscripten · FastAPI |
| Compiladores | Jison · Flex · Bison · Babel · LLVM IR |
| Inteligencia artificial y datos | PyTorch · gensim · NLTK · scikit-learn · Qiskit · NeuPy · GeNIe · PDDL · Jupyter |
| Bases de datos | SQL Server · SQL |
| Modelado y gestión | UML · AML · StarUML · Enterprise Architect |
| Calidad y despliegue | Jest · ESLint · TypeDoc · GitHub Actions · GitHub Pages · Git y GitHub |
