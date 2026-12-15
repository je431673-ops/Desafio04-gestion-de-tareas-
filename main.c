#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAREAS 100
#define MAX_TITULO 80
#define HORAS_MAXIMAS 10000.0f

typedef struct {
int id;
char titulo[MAX_TITULO];
float horas; /* Duracion en horas (> 0) */
} Tarea;

/* Prototipos de funciones */
void limpiarBufferEntrada(void);
void leerTextoNoVacio(const char *mensaje, char *destino, int tamMax);
float leerHorasValidas(const char *mensaje);
int leerEnteroEnRango(const char *mensaje, int min, int max);
int buscarIndicePorId(const Tarea tareas[], int cantidad, int id);
int contieneTextoInsensible(const char *texto, const char *busqueda);

void agregarTarea(Tarea tareas[], int *cantidad, int *siguienteId);
void actualizarTarea(Tarea tareas[], int cantidad);
void eliminarTarea(Tarea tareas[], int *cantidad);
void buscarTarea(const Tarea tareas[], int cantidad);
void ordenarTareasPorHoras(Tarea tareas[], int cantidad, int ascendente);
void mostrarResumenEstadistico(const Tarea tareas[], int cantidad);
void listarTareas(const Tarea tareas[], int cantidad);
void mostrarMenu(void);

int main(void) {
Tarea tareas[MAX_TAREAS];
int cantidad = 0;
int siguienteId = 1;
int opcion;
int orden;

do {
    mostrarMenu();
    opcion = leerEnteroEnRango("Seleccione una opcion: ", 0, 7);

    switch (opcion) {
        case 1:
            agregarTarea(tareas, &cantidad, &siguienteId);
            break;
        case 2:
            actualizarTarea(tareas, cantidad);
            break;
        case 3:
            eliminarTarea(tareas, &cantidad);
            break;
        case 4:
            buscarTarea(tareas, cantidad);
            break;
        case 5:
            orden = leerEnteroEnRango(
                "Ordenar por horas (1: Menor a mayor, 2: Mayor a menor): ", 1, 2
            );
            ordenarTareasPorHoras(tareas, cantidad, orden == 1);
            break;
        case 6:
            mostrarResumenEstadistico(tareas, cantidad);
            break;
        case 7:
            listarTareas(tareas, cantidad);
            break;
        case 0:
            printf("\nSaliendo del sistema. ¡Muchos exitos en el Desafio 4!\n");
            break;
        default:
            printf("\nOpcion no valida.\n");
            break;
    }
} while (opcion != 0);

return 0;


}

/* Limpia restos de entrada en stdin tras lecturas con scanf o lineas largas /
void limpiarBufferEntrada(void) {
int c;
while ((c = getchar()) != '\n' && c != EOF) {
/ descartar caracteres sobrantes */
}
}

/* Lee una cadena no vacia y elimina el salto de linea final si existe */
void leerTextoNoVacio(const char *mensaje, char *destino, int tamMax) {
size_t len;
size_t i;
int tieneCaracterVisible;

while (1) {
    printf("%s", mensaje);
    if (fgets(destino, tamMax, stdin) != NULL) {
        len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            limpiarBufferEntrada();
        }

        tieneCaracterVisible = 0;
        for (i = 0; destino[i] != '\0'; i++) {
            if (!isspace((unsigned char)destino[i])) {
                tieneCaracterVisible = 1;
                break;
            }
        }

        if (tieneCaracterVisible) {
            return;
        }
    }
    printf("Error: el texto no puede estar vacio.\n");
}


}

/* Lee un numero flotante positivo dentro de un margen razonable */
float leerHorasValidas(const char *mensaje) {
float valor;
while (1) {
printf("%s", mensaje);
if (scanf("%f", &valor) == 1) {
limpiarBufferEntrada();
if (valor > 0.0f && valor <= HORAS_MAXIMAS) {
return valor;
}
printf("Error: ingrese un valor mayor a 0 y menor o igual a %.0f.\n", HORAS_MAXIMAS);
} else {
limpiarBufferEntrada();
printf("Error: entrada invalida. Ingrese un numero.\n");
}
}
}

/* Lee un entero validando que este dentro de [min, max] */
int leerEnteroEnRango(const char *mensaje, int min, int max) {
int valor;
while (1) {
printf("%s", mensaje);
if (scanf("%d", &valor) == 1) {
limpiarBufferEntrada();
if (valor >= min && valor <= max) {
return valor;
}
printf("Error: ingrese un numero entre %d y %d.\n", min, max);
} else {
limpiarBufferEntrada();
printf("Error: entrada invalida. Ingrese un numero entero.\n");
}
}
}

/* Retorna el indice de una tarea por ID o -1 si no existe */
int buscarIndicePorId(const Tarea tareas[], int cantidad, int id) {
int i;
for (i = 0; i < cantidad; i++) {
if (tareas[i].id == id) {
return i;
}
}
return -1;
}

/* Verifica si 'busqueda' aparece dentro de 'texto' sin distinguir mayusculas */
int contieneTextoInsensible(const char *texto, const char *busqueda) {
size_t lenTexto = strlen(texto);
size_t lenBusq = strlen(busqueda);
size_t i;
size_t j;

if (lenBusq == 0 || lenBusq > lenTexto) {
    return 0;
}

for (i = 0; i <= lenTexto - lenBusq; i++) {
    j = 0;
    while (j < lenBusq &&
           tolower((unsigned char)texto[i + j]) == tolower((unsigned char)busqueda[j])) {
        j++;
    }
    if (j == lenBusq) {
        return 1;
    }
}
return 0;


}

/* Agrega una nueva tarea si hay espacio disponible */
void agregarTarea(Tarea tareas[], int *cantidad, int *siguienteId) {
Tarea nueva;

if (*cantidad >= MAX_TAREAS) {
    printf("\nError: se alcanzo el limite maximo de %d tareas.\n", MAX_TAREAS);
    return;
}

nueva.id = (*siguienteId)++;
leerTextoNoVacio("Ingrese el titulo de la tarea: ", nueva.titulo, MAX_TITULO);
nueva.horas = leerHorasValidas("Ingrese la cantidad de horas: ");

tareas[*cantidad] = nueva;
(*cantidad)++;

printf("\nTarea agregada con exito (ID #%d).\n", nueva.id);


}

/* Modifica titulo y horas de una tarea existente por ID */
void actualizarTarea(Tarea tareas[], int cantidad) {
int id;
int idx;

if (cantidad == 0) {
    printf("\nNo hay tareas cargadas para actualizar.\n");
    return;
}

id = leerEnteroEnRango("Ingrese el ID de la tarea a actualizar: ", 1, 1000000);
idx = buscarIndicePorId(tareas, cantidad, id);

if (idx == -1) {
    printf("\nNo existe una tarea con el ID #%d.\n", id);
    return;
}

printf("Actualizando [#%d] %s (%.2f hs)\n", tareas[idx].id, tareas[idx].titulo, tareas[idx].horas);
leerTextoNoVacio("Nuevo titulo: ", tareas[idx].titulo, MAX_TITULO);
tareas[idx].horas = leerHorasValidas("Nuevas horas: ");

printf("\nTarea #%d actualizada correctamente.\n", tareas[idx].id);


}

/* Elimina una tarea por ID y desplaza los elementos siguientes */
void eliminarTarea(Tarea tareas[], int *cantidad) {
int id;
int idx;
int i;

if (*cantidad == 0) {
    printf("\nNo hay tareas cargadas para eliminar.\n");
    return;
}

id = leerEnteroEnRango("Ingrese el ID de la tarea a eliminar: ", 1, 1000000);
idx = buscarIndicePorId(tareas, *cantidad, id);

if (idx == -1) {
    printf("\nNo existe una tarea con el ID #%d.\n", id);
    return;
}

for (i = idx; i < (*cantidad) - 1; i++) {
    tareas[i] = tareas[i + 1];
}
(*cantidad)--;

printf("\nTarea #%d eliminada correctamente.\n", id);


}

/* Busca tareas por ID exacto o por subcadena en el titulo */
void buscarTarea(const Tarea tareas[], int cantidad) {
int modo;
int id;
int idx;
char consulta[MAX_TITULO];
int coincidencias;
int i;

if (cantidad == 0) {
    printf("\nNo hay tareas cargadas para buscar.\n");
    return;
}

modo = leerEnteroEnRango("Buscar por (1: ID, 2: Texto en titulo): ", 1, 2);

if (modo == 1) {
    id = leerEnteroEnRango("Ingrese el ID: ", 1, 1000000);
    idx = buscarIndicePorId(tareas, cantidad, id);
    if (idx == -1) {
        printf("\nNo se encontro ninguna tarea con ID #%d.\n", id);
    } else {
        printf("\nEncontrada: [ID #%d] %s | %.2f hs\n",
               tareas[idx].id, tareas[idx].titulo, tareas[idx].horas);
    }
} else {
    coincidencias = 0;
    leerTextoNoVacio("Ingrese texto a buscar: ", consulta, MAX_TITULO);

    printf("\n--- Resultados de busqueda ---\n");
    for (i = 0; i < cantidad; i++) {
        if (contieneTextoInsensible(tareas[i].titulo, consulta)) {
            printf("[ID #%d] %s | %.2f hs\n", tareas[i].id, tareas[i].titulo, tareas[i].horas);
            coincidencias++;
        }
    }
    if (coincidencias == 0) {
        printf("Sin coincidencias para '%s'.\n", consulta);
    }
}


}

/* Ordena las tareas por horas en orden ascendente o descendente (Selection Sort) */
void ordenarTareasPorHoras(Tarea tareas[], int cantidad, int ascendente) {
int i;
int j;
int mejorIdx;
int esMejor;
Tarea aux;

if (cantidad < 2) {
    printf("\nSe requieren al menos 2 tareas para ordenar.\n");
    return;
}

for (i = 0; i < cantidad - 1; i++) {
    mejorIdx = i;
    for (j = i + 1; j < cantidad; j++) {
        esMejor = ascendente
            ? (tareas[j].horas < tareas[mejorIdx].horas)
            : (tareas[j].horas > tareas[mejorIdx].horas);

        if (esMejor) {
            mejorIdx = j;
        }
    }
    if (mejorIdx != i) {
        aux = tareas[i];
        tareas[i] = tareas[mejorIdx];
        tareas[mejorIdx] = aux;
    }
}

printf("\nTareas ordenadas de forma %s.\n", ascendente ? "ascendente" : "descendente");
listarTareas(tareas, cantidad);


}

/* Calcula horas totales y muestra las tareas con mayor y menor duracion */
void mostrarResumenEstadistico(const Tarea tareas[], int cantidad) {
float totalHoras;
float maxHoras;
float minHoras;
int i;

if (cantidad == 0) {
    printf("\nNo hay tareas cargadas para mostrar estadisticas.\n");
    return;
}

totalHoras = 0.0f;
maxHoras = tareas[0].horas;
minHoras = tareas[0].horas;

for (i = 0; i < cantidad; i++) {
    totalHoras += tareas[i].horas;
    if (tareas[i].horas > maxHoras) {
        maxHoras = tareas[i].horas;
    }
    if (tareas[i].horas < minHoras) {
        minHoras = tareas[i].horas;
    }
}

printf("\n=== RESUMEN ESTADISTICO ===\n");
printf("Total de tareas : %d\n", cantidad);
printf("Horas totales   : %.2f hs\n", totalHoras);

printf("Mayor duracion (%.2f hs):\n", maxHoras);
for (i = 0; i < cantidad; i++) {
    if (tareas[i].horas == maxHoras) {
        printf("  - [ID #%d] %s\n", tareas[i].id, tareas[i].titulo);
    }
}

printf("Menor duracion (%.2f hs):\n", minHoras);
for (i = 0; i < cantidad; i++) {
    if (tareas[i].horas == minHoras) {
        printf("  - [ID #%d] %s\n", tareas[i].id, tareas[i].titulo);
    }
}


}

/* Muestra la lista completa de tareas */
void listarTareas(const Tarea tareas[], int cantidad) {
int i;

if (cantidad == 0) {
    printf("\nNo hay tareas registradas.\n");
    return;
}

printf("\n=== TAREAS REGISTRADAS ===\n");
for (i = 0; i < cantidad; i++) {
    printf("%2d. [ID #%d] %-32s %.2f hs\n",
           i + 1, tareas[i].id, tareas[i].titulo, tareas[i].horas);
}


}

/* Imprime el menu principal */
void mostrarMenu(void) {
printf("\n====================================\n");
printf("   SISTEMA DE GESTION DE TAREAS\n");
printf("====================================\n");
printf("1. Agregar tarea\n");
printf("2. Actualizar tarea\n");
printf("3. Eliminar tarea\n");
printf("4. Buscar tarea\n");
printf("5. Ordenar tareas por horas\n");
printf("6. Calcular horas totales, max y min\n");
printf("7. Listar tareas\n");
printf("0. Salir\n");
}
