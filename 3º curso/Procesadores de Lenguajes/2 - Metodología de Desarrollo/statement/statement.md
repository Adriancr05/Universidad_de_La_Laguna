[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=22643409)
# Instrucciones para la práctica Metodología de desarrollo de los laboratorios

## Aprender a Usar Incidencias

Convertir cada uno de los ejercicios de esta práctica en una incidencia (issue) https://docs.github.com/en/issues 

Se ha de hacer paso a paso, a medida que se vaya abordando cada tarea.

El título de cada incidencia debe ser el número del ejercicio.

La descripción de la incidencia deber contener lo solicitado en el ejercicio.

## Aprender a Usar un Editor en la Nube 

Hay múltiples formas de editar en la nube un repositorio GitHub: 

1. Editar directamente usando el [editor on-line de GitHub](https://docs.github.com/es/repositories/working-with-files/managing-files/editing-files)
2. Usar [Codespaces](editores-en-la-nube#codespaces) Puesto que la organización ULL-ESIT-PL-2526 está bajo el paraguas de GitHub Education dispones de este servicio
3. [Usar el editor GitHub.dev](https://docs.github.com/en/codespaces/the-githubdev-web-based-editor): se activa simplemente  tecleando el punto cuando se está visitando el repo

**En esta práctica deberás usar VSCode y Codespaces**.

[githubdev]: https://docs.github.com/en/codespaces/the-githubdev-web-based-editor
[codespaces]: https://docs.github.com/en/codespaces/quickstart

## Crea tu repo profile

Siguiendo las instrucciones en la documentación de GitHub [Managing your profile README](https://docs.github.com/en/account-and-profile/setting-up-and-managing-your-github-profile/customizing-your-profile/managing-your-profile-readme) añade un README a tu perfil de GitHub para que otras personas sepan sobre ti.

GitHub muestra el README de tu perfil al inicio de tu página de perfil.

Tú decides qué información incluir en el README de tu perfil. Como mínimo se ha indicar que se es un estudiante del grado en Ingeniería Informática de la ULL.

Puedes encontrar ejemplos curiosos de *repos profile* en esta referencia:

* [abhisheknaiidu/awesome-github-profile-readme](https://github.com/abhisheknaiidu/awesome-github-profile-readme)
* La misma información pero en [la web](https://zzetao.github.io/awesome-github-profile/) asociada
* [articles about how to write a profile readme](https://github.com/abhisheknaiidu/awesome-github-profile-readme#articles). 


## Configuración de Codespaces con un Dockerfile

En el directorio `.devcontainer` conteniendo los ficheros `.devcontainer.json` y `Dockerfile`, rellene el resto del dockerfile para que se instalen las herramientas de desarrolo en C flex y bison.

```Dockerfile
# Due to the build block in the devcontainer.json, GitHub Codespaces runs:
#            docker build -f .devcontainer/Dockerfile .
# The resulting image becomes your Codespace environment

# FROM specifies the parent image on which the generated Docker image will be based. 
FROM mcr.microsoft.com/devcontainers/base:ubuntu-22.04

# Sets an environment variable inside the image and applies to all subsequent commandsAvoid interactive apt prompts
# It means: "Never ask me questions. Just use defaults."
ENV DEBIAN_FRONTEND=noninteractive

# RUN executes a command at "image build time"
RUN Rellene aquí para instalar las herramientas de desarrollo en C Flex y Bison
```

Una vez instalados [flex](https://westes.github.io/flex/manual/) y [bison](https://www.gnu.org/software/bison/manual/bison.html) pruebe a compilar y ejecutar un programa de ejemplo para verificar que funcionan correctamente.

Añada al informe de la práctica los programas de ejemplo, una descripción de lo que hacen y la salida que se obtiene al ejecutarlos.

## Configuración de VSCode para trabajar en el Codespace

Para trabajar con VSCode usando como máquina remota un Codespace siga las instrucciones de GitHub: 

https://docs.github.com/en/codespaces/developing-in-a-codespace/using-github-codespaces-in-visual-studio-code

## Elaborar el informe de la práctica

Utilizar lo aprendido en la práctica de elaboración de informes.

## Resultados

- "Informe elaborado correctamente"
- "Se ha solicitado el descuento para estudiantes"
- "Una incidencia por cada ejercicio" 
- "Creado un repo profile en GitHub (poner enlace al usuario en el informe)"
- "Se ha configurado Codespaces con el Dockerfile"
- "Se instalan flex y bison (poner en el informe la descripción del contenido y el comportamiento de un ejemplo)"
- "Se ha usado VSCode para trabajar en el Codespace (poner una captura de pantalla en el informe)"
- "Se ha entregado el enlace y es navegable en el campus virtual"

## Referencias

* [Solicita tu ingreso a GitHub Education como estudiante](https://docs.github.com/en/education/about-github-education/github-education-for-students/apply-to-github-education-as-a-student)
* [Curso OCW de la de la Universidad de La Laguna INTEGRACIÓN DE LAS HERRAMIENTAS “GITHUB EDUCATION” EN EL AULA.](https://campusvirtual.ull.es/ocw/pluginfile.php/19489/mod_resource/content/3/_site/index.html)
* [Configurar un Codespace](https://docs.github.com/en/codespaces/quickstart)
* [Mastering (GitHub) Markdown](https://guides.github.com/features/mastering-markdown/#examples)
* Flex
    * Stanford course [flex in a nutshell](https://web.stanford.edu/class/archive/cs/cs143/cs143.1128/handouts/050%20Flex%20In%20A%20Nutshell.pdf) 
    * [flex manual](https://westes.github.io/flex/manual/) 
    * [OCW ULL PROCESADORES DE LENGUAJES: flex](https://campusvirtual.ull.es/ocw/mod/resource/view.php?id=1823)
* [bison](https://www.gnu.org/software/bison/manual/bison.html) y 
* [Configurar un `VSCode` local para trabajar en un Codespace](https://docs.github.com/en/codespaces/developing-in-a-codespace/using-github-codespaces-in-visual-studio-code)
* [How to use VS Code to submit an assignment to Github Classroom (initially empty repository)](https://youtu.be/iqW_yzZkU_8) Vídeo que muestra como deben hacer los estudiantes para aceptar, trabajar y entregar una tarea asignada con GHC usando el editor VS Code
* [Convertir las preguntas de esta práctica en incidencias](https://docs.github.com/en/issues)
* [Crear un `Repo Profile`](https://docs.github.com/en/account-and-profile/setting-up-and-managing-your-github-profile/customizing-your-profile/managing-your-profile-readme)
* [Documentación GitHub sobre la Interfaz Web](editores-en-la-nube#documentacion-github-interfaz-web)
* [GitHub Glossary](https://docs.github.com/en/free-pro-team@latest/github/getting-started-with-github/github-glossary)

