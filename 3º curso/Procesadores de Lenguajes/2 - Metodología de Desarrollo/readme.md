[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=22643409)

# Práctica 2 - Metodología de Desarrollo

## `hello.l`

El fichero `hello.l` define un analizador léxico usando Flex. Contiene reglas basadas en expresiones regulares que identifican secuencias de caracteres de la entrada estándar. Cuando una regla se reconoce, se ejecuta código en C asociado a la acción. Flex genera el archivo `lex.yy.c`, que implementa la función `yylex()`. El programa resultante procesa la entrada carácter a carácter y ejecuta las acciones definidas.

## `hello.y`

El fichero `hello.y` define una gramática en Bison para construir un analizador sintáctico. Bison genera el archivo `hello.tab.c`, que contiene el parser `yyparse()`. El programa analiza la entrada siguiendo reglas gramaticales y ejecuta acciones semánticas escritas en C. A diferencia de Flex, que trabaja a nivel de caracteres, Bison trabaja a nivel de tokens y estructuras del lenguaje.