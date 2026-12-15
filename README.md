# Sistema de Gestión de Tareas y Horas en C — Desafío 4

Aplicación de consola desarrollada en **C** para la gestión integral de tareas y control de tiempos dedicados, diseñada bajo estándares de código modular, validación estricta de entradas y cálculo estadístico preciso.

---

## Funcionalidades Principales

* **Agregar tarea (`agregarTarea`):** Registra una nueva tarea asignándole un ID único autoincremental, validando que el título no esté vacío y que las horas sean un valor numérico positivo.
* **Actualizar tarea (`actualizarTarea`):** Permite modificar el título y la carga horaria de una tarea existente buscando por su ID.
* **Eliminar tarea (`eliminarTarea`):** Elimina un registro por ID y compacta el arreglo para mantener la integridad de los datos.
* **Buscar tarea (`buscarTarea`):** Soporta búsqueda exacta por **ID** y búsqueda parcial insensible a mayúsculas/minúsculas por **título**.
* **Ordenar tareas (`ordenarTareasPorHoras`):** Ordena la lista por cantidad de horas en forma ascendente (menor a mayor) o descendente (mayor a menor) mediante el algoritmo *Selection Sort*.
* **Resumen estadístico (`mostrarResumenEstadistico`):** Calcula con precisión el **total de horas acumuladas** e identifica las tareas con **mayor** y **menor** duración (incluyendo soporte para empates).
* **Listado general (`listarTareas`):** Muestra todas las tareas registradas en formato tabular claro.

---

## Decisiones Técnicas y Estructura del Código

1. **Estructuras de datos (`struct` y arrays):**
   Se definió el tipo `Tarea` (`id`, `titulo`, `horas`) almacenado en un arreglo estático `Tarea tareas[MAX_TAREAS]`, lo que garantiza acceso directo por índice y simplicidad en el manejo de memoria.
2. **Uso de punteros y paso por referencia:**
   * Las funciones que alteran el estado global del arreglo (`agregarTarea`, `eliminarTarea`) reciben punteros (`int *cantidad`, `int *siguienteId`) para actualizar directamente las variables de `main`.
   * Las funciones de solo lectura (`buscarTarea`, `mostrarResumenEstadistico`, `listarTareas`) reciben el arreglo como `const Tarea tareas[]` para prevenir modificaciones accidentales.
3. **Validación defensiva de entradas:**
   Se implementaron funciones auxiliares (`leerTextoNoVacio`, `leerHorasValidas`, `leerEnteroEnRango`, `limpiarBufferEntrada`) que evitan desbordamientos, cadenas en blanco, letras en campos numéricos y residuos en el búfer `stdin`.
4. **Compatibilidad con estándares C89/C90 y superiores:**
   Todas las variables locales se declaran al inicio de cada bloque de función, asegurando compilación limpia sin errores ni advertencias en Dev-C++ y GCC.

---

## Estructura del Repositorio

```text
├── src/
│   └── main.c               # Código fuente principal comentado
├── docs/
│   ├── pseudocodigo.md      # Pseudocódigo actualizado de la versión final
│   └── diagrama-flujo.png   # Diagrama de flujo del sistema final
├── .gitignore               # Exclusión de binarios (.exe, .o) y temporales del IDE
└── README.md                # Documentación del proyecto
