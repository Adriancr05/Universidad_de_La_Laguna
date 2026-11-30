# Tratamiento Inteligente de Datos

| **Curso**        | 3º · 2º cuatrimestre · 2025/2026                             |
| ---------------- | ------------------------------------------------------------ |
| **Créditos**     | 6 ECTS · Obligatoria · Itinerario de Computación             |
| **Departamento** | Ingeniería Informática y de Sistemas · Ingeniería Industrial |

Introducción a la **minería de datos** y la **extracción de conocimiento**: cómo pasar de un conjunto de datos a un modelo que clasifique, prediga o agrupe. La asignatura recorre las técnicas clásicas de **clasificación, regresión y agrupamiento**, trabajadas sobre todo en **R** y **Python** con cuadernos de Jupyter, y termina con **redes neuronales** para clasificar y agrupar y con una introducción al **aprendizaje automático cuántico**.

📄 [Formulario del módulo II](Formulario.pdf), resumen propio de las fórmulas de clasificación, regresión y agrupamiento.

## Temario

| Módulo | Contenido |
|--------|-----------|
| I. Introducción | Qué es la extracción de conocimiento y las fases del proceso (KDD): selección, preprocesado, transformación, minería e interpretación. |
| II. Clasificación, regresión y agrupamiento | **Árboles de clasificación** y su evaluación (matriz de confusión, validación cruzada, curvas ROC). **Clasificadores bayesianos** (Naive Bayes). **Modelos de regresión** lineal y árboles de regresión. **Agrupamiento** basado en prototipos (k-means), jerárquico y basado en densidad (DBSCAN). **Detección de anomalías**. Métodos *ensemble*. |
| III. Redes neuronales | **Recuperación de información** en documentos (bolsa de palabras, TF-IDF). **Clasificadores neuronales**: perceptrón simple y multicapa. **Agrupamiento neuronal**: mapas autoorganizados (SOM) y redes de contrapropagación (CPN). |

## Prácticas

| Nº | Práctica | Lenguaje | Qué se hace |
|----|----------|:--------:|-------------|
| 1 | [Predicción con técnicas clásicas](1%20-%20Predicci%C3%B3n%20con%20t%C3%A9cnicas%20cl%C3%A1sicas) | R | Examen práctico: predecir **enfermedades cardíacas** (Cleveland) con un **árbol de clasificación** ajustado por validación cruzada y con **Naive Bayes**, comparando sus métricas en validación. |
| 2 | [Agrupamiento con técnicas clásicas](2%20-%20Agrupamiento%20con%20t%C3%A9cnicas%20cl%C3%A1sicas) | Python | Examen práctico: segmentar **clientes mayoristas** con **k-means**, elegir `k` con los métodos del **codo** y **silhouette**, visualizar con **PCA** y explicar los grupos con un árbol de clasificación. |
| 3 | [k-means](3%20-%20k-means) | Python | Agrupamiento de los **vinos** del conjunto *Wine*: descripción de los grupos y elección del número óptimo de grupos. |
| 4 | [Mahalanobis](4%20-%20Mahalanobis) | R | **Detección de anomalías** con la **distancia de Mahalanobis** sobre los datos de calidad del aire (*airquality*). |
| 5 | [Recuperación de información en la Web](5%20-%20Recuperaci%C3%B3n%20de%20Informaci%C3%B3n%20en%20la%20Web) | Python | Descarga de páginas web, representación **TF-IDF** y **agrupamiento** con k-means. Con las palabras *bird*, *fly* y *car*, la [interpretación](5%20-%20Recuperaci%C3%B3n%20de%20Informaci%C3%B3n%20en%20la%20Web/interpretacion.txt) relaciona cada grupo con una de ellas. |
| 6 | [QML](6%20-%20QML) | Python | **Aprendizaje automático cuántico** con **Qiskit**: un clasificador cuántico variacional (VQC) frente a un SVM clásico con el conjunto *Iris*. |
| 7 | [Perceptrón simple y MLP](7%20-%20Generalizaci%C3%B3n%20con%20Perceptr%C3%B3n%20Simple%20y%20MLP) | Python | Reconocimiento de **dígitos manuscritos** (*optdigits*) con un **perceptrón multicapa** de scikit-learn. |
| 8 | [SOM y CPN](8%20-%20Generalizaci%C3%B3n%20con%20SOM%20y%20CPN) | Python | Los mismos dígitos con un **mapa autoorganizado** y una **red de contrapropagación** con NeuPy. |

En las prácticas 7 y 8 se parte de los scripts del profesor (Patricio García, licencia GPL 3). El trabajo propio son las ejecuciones y el análisis de resultados que recogen los `log.txt`.

## Resultados destacados

| Práctica | Resultado |
|----------|-----------|
| 6 - QML | Con las 4 características de *Iris*, el **SVM clásico** acierta el 99 % en test y el **VQC** el 56 %. Reduciendo a 2 características con PCA, el VQC sube al 66 %. Los clasificadores cuánticos simulados aún quedan lejos de los clásicos en este problema. |
| 7 - MLP | Hasta un **98,3 %** de acierto en validación reconociendo dígitos, según la configuración probada. |
| 8 - SOM y CPN | **96,2 %** de acierto en test. |

## Ejecución

- **Cuadernos de Jupyter** (prácticas 1 a 4 y 6): pensados para Google Colab. Los de R usan el kernel `ir` y los de Python instalan sus dependencias en las primeras celdas (pandas, scikit-learn, matplotlib, seaborn, Qiskit).
- **Práctica 5:** el script agrupa las páginas descargadas en una carpeta `html/`, que no se incluye en el repositorio (eran 36 páginas descargadas de la web).

  ```bash
  python3 -m pip install nltk beautifulsoup4 scikit-learn
  python3 clusters.py        # agrupa las páginas guardadas en ./html
  ```

- **Prácticas 7 y 8:**

  ```bash
  python3 mlp.py             # práctica 7: necesita numpy, matplotlib y scikit-learn
  sudo ./install_neupy.sh    # práctica 8: crea un entorno con Python 3.8 y NeuPy
  source /opt/env-neupy/bin/activate
  python3 som.py
  ```

**Tecnologías:** R · Python · Jupyter · pandas · scikit-learn · NLTK · Beautiful Soup · Qiskit · NeuPy · matplotlib
