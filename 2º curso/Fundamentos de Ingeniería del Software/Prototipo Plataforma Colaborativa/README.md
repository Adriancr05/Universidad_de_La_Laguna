# Proyecto PlataformaColaborativa

Este es un repositorio colaborativo para el desarrollo de la plataforma colaborativa. Aquí encontrarás todo lo necesario para clonar el proyecto, trabajar de forma ordenada con ramas y colaborar en equipo.

---

## 🔧 Instrucciones para colaborar

### 📌 1. Clonar el repositorio

```bash
Entiendo que si han pasado por IB todos pueden clonar con ssh:
git clone git@github.com:TU_USUARIO/Plataforma_Colaborativa.git
cd Plataforma_Colaborativa
```

### 🌿 2. Crear una rama nueva antes de hacer cambios
Cada funcionalidad o corrección debe ir en su propia rama. Así mantenemos el trabajo organizado y evitamos errores en la rama principal (main).

```bash
git checkout -b tu-nombre/nombre-de-la-tarea
Ejemplo: git checkout -b abel/clase_usuario
```

### 💾 3. Hacer tus cambios y guardarlos
```bash
# Añadir archivos modificados
git add .

# Guardar cambios con un mensaje claro
git commit -m "Clase Usuario creada"
```

### 🚀 4. Subir tu rama al repositorio
```bash
git push origin tu-nombre/nombre-de-la-tarea
Después de subir, entra a GitHub y crea un Pull Request (PR) para que el equipo revise tus cambios.
```

### 📥 5. Fusionar los cambios a main
Una vez aprobado el Pull Request, puedes fusionar tus cambios a la rama principal (main) directamente desde GitHub (botón "Merge").

### 🔄 6. Actualizar tu rama con los últimos cambios
Antes de empezar una nueva tarea o si llevas un tiempo sin trabajar:

```bash
git checkout main
git pull origin main
Así siempre tendrás la versión más reciente del proyecto.
