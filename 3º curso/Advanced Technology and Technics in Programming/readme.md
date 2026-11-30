# Advanced Technology and Technics in Programming

| **Year**       | 3rd · Winter semester · 2025/2026 · Erasmus+ at UHK              |
| -------------- | ---------------------------------------------------------------- |
| **Credits**    | 6 ECTS · KIKM/APPRO                                              |
| **Department** | Department of Informatics and Quantitative Methods (KIKM)        |

Course taken during my Erasmus+ exchange at the **University of Hradec Králové** (Czech Republic), taught entirely in English. It surveys the technologies currently used in professional software development, from component models and enterprise frameworks to web services and advanced web applications. The course is assessed through a **project chosen by the student** and approved by the lecturer: it is presented running, the source code is discussed, and an oral exam follows.

## Syllabus

| Topic | Content |
|-------|---------|
| 1. Component technology | Software components and component-based development. |
| 2. Java Enterprise Edition | The Java EE platform for enterprise applications. |
| 3. Spring Framework | Spring as an alternative and complement to Java EE. |
| 4. Web services and SOA | **Web services** and **service-oriented architecture**. |
| 5. Model-driven architecture | Generating applications from models (**MDA**). |
| 6. Aspect-oriented programming | Separating cross-cutting concerns (**AOP**). |
| 7. Object-relational mapping | Persisting objects in relational databases with **ORM** tools (Hibernate, MyBatis). |
| 8. Advanced web applications | Modern techniques for building web applications. |

## Featured project: scientific calculator in WebAssembly

📁 [`Scientific Calculator/`](Scientific%20Calculator) · 📄 [Report](Scientific%20Calculator/docs/report.pdf)

A scientific calculator whose engine is written in **C++** and compiled to **WebAssembly** with **Emscripten**, so it runs in the browser at near-native speed. The web page only handles the interface and passes each expression to the compiled code.

The engine works as a classic three-stage pipeline:
1. **Tokenizer**: splits the expression into numbers, operators, functions, parentheses and commas. It tells the unary minus apart from subtraction by inserting an implicit zero.
2. **Shunting Yard** (Dijkstra): converts the infix expression to **reverse Polish notation**, respecting precedence and the right associativity of `^`.
3. **Stack-based evaluator**: computes the result of the RPN expression.

| Supported | |
|-----------|---|
| Operators | `+` `-` `*` `/` `%` `^` |
| Functions | `sin` `cos` `tan` `asin` `acos` `atan` `sqrt` `exp` `abs` `ln` `log(x)` `log(b, x)` `pow(x, y)` `max(...)` `min(...)` |
| Errors | Division by zero, domain errors (`sqrt(-1)`, `log(0)`), wrong number of arguments, unknown functions... |

Errors are thrown in C++ as `CalcError` exceptions. Because exceptions cannot cross the boundary between WebAssembly and JavaScript, `evaluate_expression` catches them and returns the message as a string that the page shows to the user. The report also covers the other challenges of the project: passing strings through the linear memory of WebAssembly and waiting for the module to load before enabling the interface.

## Lab work: RESTful API with FastAPI

📁 [`RESTful API/`](RESTful%20API) · 📄 [Guide](RESTful%20API/Readme.pdf)

A small **REST** service in Python that implements the four **CRUD** operations on a collection of items stored in memory. The data model is a **Pydantic** class (`Item`, with an `id`, a `name` and an optional `description`), so FastAPI validates every request automatically and documents the API with **OpenAPI**.

| Method | Route | Action | Errors |
|--------|-------|--------|--------|
| `POST` | `/items/` | Create an item | `400` if the id already exists |
| `GET` | `/items/` | List all items | |
| `GET` | `/items/{item_id}` | Read one item | `404` if it does not exist |
| `PUT` | `/items/{item_id}` | Replace an item | `404` if it does not exist |
| `DELETE` | `/items/{item_id}` | Delete an item | `404` if it does not exist |

The screenshot shows the server log while the API is tested from the interactive **Swagger UI** at `/docs`, including the `404` answers for items that do not exist.

## Build and run

### RESTful API

```bash
cd "RESTful API"
python3 -m venv venv && source venv/bin/activate   # On Windows: venv\Scripts\activate
pip install fastapi uvicorn
uvicorn main:app --reload    # open http://127.0.0.1:8000/docs
```

### Scientific calculator

```bash
cd "Scientific Calculator"

# Compile the C++ engine to WebAssembly (requires Emscripten)
em++ src/calculator.cc src/wasm_interface.cc -o web/calculator.js -std=c++17 -O3 -fexceptions \
  -s MODULARIZE=1 -s EXPORT_ES6=1 \
  -s EXPORTED_FUNCTIONS="['_evaluate_expression']" \
  -s EXPORTED_RUNTIME_METHODS="['cwrap']"

# Serve the page (WebAssembly modules cannot be loaded from file://)
cd web
python3 -m http.server 8080   # open http://localhost:8080
```

The compiled `calculator.js` and `calculator.wasm` are already included, so the second step is enough to try it.

**Technologies:** C++17 · WebAssembly · Emscripten · JavaScript (ES6 modules) · HTML5 · CSS3 · Python · FastAPI · Pydantic · Uvicorn
