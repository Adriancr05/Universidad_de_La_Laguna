# Inteligencia Artificial Avanzada

| **Curso**        | 3º · 2º cuatrimestre · 2025/2026                     |
| ---------------- | ---------------------------------------------------- |
| **Créditos**     | 6 ECTS · Obligatoria · Itinerario de Computación     |
| **Departamento** | Ingeniería Informática y de Sistemas                 |

Continuación de la inteligencia artificial de segundo, centrada en **razonar y decidir con incertidumbre**. La primera mitad trabaja con modelos probabilísticos: distribuciones conjuntas, **redes bayesianas**, **redes de decisión** y modelos temporales, diseñados y evaluados con **GeNIe**. La segunda mitad es una introducción al **procesamiento del lenguaje natural**, desde los modelos de Markov hasta las redes neuronales y los Transformers, implementados en **Python** con **PyTorch**. La asignatura termina con la **planificación clásica** en PDDL.

## Temario

| Tema | Contenido |
|------|-----------|
| 1. Representación de la incertidumbre | Probabilidad, distribuciones conjuntas, independencia e independencia condicional. |
| 2. Razonamiento con incertidumbre | **Redes bayesianas**: estructura, tablas de probabilidad condicional e inferencia. |
| 3. Decisión con incertidumbre | Teoría de la utilidad, **diagramas de influencia** y redes de decisión, valor de la información. |
| 4. Aprendizaje en modelos de incertidumbre | Aprendizaje de parámetros y de estructura de redes bayesianas a partir de datos. |
| 5. Razonamiento en tiempo y espacio | **Redes bayesianas dinámicas** y modelos de Markov. |
| 6. Procesamiento del lenguaje natural | Modelos probabilísticos de lenguaje (**n-gramas**, suavizado, perplejidad), **embeddings**, redes neuronales para PLN y **Transformers**. |
| 7. Planificación | **Planificación clásica**, representación en **PDDL** y búsqueda de planes. |

## Prácticas

| Nº | Práctica | Qué se hace |
|----|----------|-------------|
| 1 | [Inferencia condicional en distribuciones binarias](1%20-%20Inferencia%20Condicional%20en%20Distribuciones%20Discretas%20Binarias) | Programa en **C++** que calcula una **distribución condicional** marginalizando una distribución conjunta de variables binarias, y mide cómo crece el tiempo con el número de variables. |
| 2 | [Redes bayesianas](2%20-%20Ejercicios%20de%20Redes%20Bayesianas) | Modelado de siete problemas como **redes bayesianas** en GeNIe (fraude con tarjetas, defectos de software, rutas...), con la estructura y las tablas justificadas. |
| 3 | [Decisión con incertidumbre](3%20-%20Decisi%C3%B3n%20con%20Incertidumbre) | **Diagramas de influencia** con nodos de decisión y de utilidad para elegir la mejor alternativa. |
| 4 | [Redes de decisión y aprendizaje](4%20-%20Redes%20de%20Decisi%C3%B3n%20y%20Aprendizaje%20en%20Redes%20Bayesianas) | Más redes de decisión y **aprendizaje de redes bayesianas** a partir de datos. |
| 5 | [Razonamiento en espacio y tiempo](5%20-%20Razonamiento%20con%20Incertidumbre%20en%20Espacio%20y%20Tiempo) | **Redes bayesianas dinámicas** que evolucionan a lo largo del tiempo. |
| 6 | [Análisis de Markov](6%20-%20An%C3%A1lisis%20de%20Markov) | **Modelo de lenguaje de n-gramas** sobre letras de canciones de Gustavo Cerati, León Gieco y Luis Alberto Spinetta: suavizado de Laplace, generación de frases, log-verosimilitud y **perplejidad**. Incluye un script para descargar las letras y una nube de palabras. |
| 7 | [Redes neuronales](7%20-%20Redes%20Neuronales) | **Word embeddings** con Word2Vec (gensim): palabras similares, visualización con PCA y t-SNE, y exportación al TensorFlow Embedding Projector. |
| 8 | [Clasificación con redes PAD y RNN](8%20-%20Clasificaci%C3%B3n%20Redes%20PAD%20y%20RNN) | Red de **Bengio** (PAD) y red recurrente de **Elman** (RNN) en PyTorch, tanto para **clasificar** canciones como para **generar** texto con muestreo top-k. |
| 9 | [Proyecto: clasificación de textos](9%20-%20Clasificaci%C3%B3n%20de%20Textos%20en%20Lenguaje%20Natural) | Clasificador **poesía vs. rap** con tres arquitecturas. Ver abajo. |
| 10 | [Planificación clásica](10%20-%20Planificaci%C3%B3n%20Cl%C3%A1sica) | Dominios y problemas en **PDDL**: mundo de bloques, torres de Hanói y 8-puzzle. |

Las prácticas 2 a 5 son redes de **GeNIe** (`.xdsl`) con su informe, y del 6 al 9 son cuadernos de **Jupyter**.

## Proyecto destacado

### 🎤 Poesía o rap: clasificación de textos con PAD, RNN y Transformer (Práctica 9)

📄 [Enunciado](9%20-%20Clasificaci%C3%B3n%20de%20Textos%20en%20Lenguaje%20Natural/docs/ProyectoPLN.pdf) · 📓 [Informe (notebook)](9%20-%20Clasificaci%C3%B3n%20de%20Textos%20en%20Lenguaje%20Natural/src/ProyectoPLN_Informe.ipynb)

A partir de dos corpus, uno de poemas y otro de letras de rap, se construye todo el proceso:
1. Preprocesado y tokenización, respetando las marcas `<CS>` y `<EOL>`.
2. Vocabulario compartido.
3. División 80/20 en entrenamiento y prueba.
4. Búsqueda de hiperparámetros para tres arquitecturas en PyTorch.

| Modelo | Arquitectura | Exactitud en test |
|--------|--------------|------------------:|
| PAD | Red de Bengio: embeddings promediados y dos capas densas | 97,4 % |
| RNN | Red recurrente | 93,4 % |
| **Transformer** | Codificador con 8 cabezas de atención y 2 capas | **98,1 %** |

Los modelos entrenados y el vocabulario están en `data/models` y `data/vocabulary`, y [`ProyectoPLN_Clasificacion.ipynb`](9%20-%20Clasificaci%C3%B3n%20de%20Textos%20en%20Lenguaje%20Natural/src/ProyectoPLN_Clasificacion.ipynb) los carga para clasificar textos nuevos.

## Ejecución

**Práctica 1 (C++ con CMake):**

```bash
cd "1 - Inferencia Condicional en Distribuciones Discretas Binarias"
mkdir build && cd build
cmake ..
make
../bin/pr1_IAA
```

**Prácticas 2 a 5:** abrir los ficheros `.xdsl` con [GeNIe](https://www.bayesfusion.com/genie/).

**Prácticas 6 a 9:** cuadernos de Jupyter, pensados para Google Colab. Las dependencias se instalan en la primera celda de cada uno: NLTK, gensim, PyTorch, scikit-learn, matplotlib.

**Práctica 10:** los ficheros `.pddl` se resuelven con cualquier planificador PDDL, por ejemplo el de [planning.domains](https://editor.planning.domains/).

**Tecnologías:** C++17 · CMake · GeNIe · Python · PyTorch · gensim · NLTK · Jupyter · PDDL
