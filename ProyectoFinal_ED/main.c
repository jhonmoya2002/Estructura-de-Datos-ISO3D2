#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arbol.h"

int leerEntero(const char *mensaje) {
    char buffer[100];
    int valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        if (sscanf(buffer, "%d", &valor) == 1) {
            return valor;
        }
        printf("Entrada no valida. Intente de nuevo.\n");
    }
}

float leerFlotante(const char *mensaje) {
    char buffer[100];
    float valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        if (sscanf(buffer, "%f", &valor) == 1 && valor > 0) {
            return valor;
        }
        printf("Peso no valido. Debe ser mayor que 0.\n");
    }
}

void leerTexto(const char *mensaje, char *destino, int tam) {
    printf("%s", mensaje);
    if (fgets(destino, tam, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        }
    }
    if (strlen(destino) == 0) {
        strcpy(destino, "Sin puerto");
    }
}

void mostrarMenu() {
    printf("\n===== TERMINAL MARITIMA DE BUENAVENTURA =====\n");
    printf("1. Registrar contenedor (RF01-RF02)\n");
    printf("2. Buscar contenedor por ID (RF03)\n");
    printf("3. Actualizar estado (RF04)\n");
    printf("4. Recorrido Preorden - Estructura (RF05)\n");
    printf("5. Recorrido Inorden - Inventario ordenado (RF05)\n");
    printf("6. Recorrido Postorden (RF05)\n");
    printf("7. Contar contenedores (RF06)\n");
    printf("8. Peso total (RF07)\n");
    printf("9. Eliminar contenedor (RF08)\n");
    printf("10. Consultar por intervalo (RF09)\n");
    printf("11. Anterior y posterior (RF10)\n");
    printf("0. Salir y liberar memoria\n");
    printf("==============================================\n");
}

int main() {
    Nodo *raiz = NULL;
    int opcion;
    char puerto[TAM_PUERTO];
    srand((unsigned int)time(NULL));

    do {
        mostrarMenu();
        opcion = leerEntero("Elija una opcion: ");

        if (opcion == 1) {
            if (contarContenedores(raiz) >= 100) {
                printf("Arbol lleno. No se pueden registrar mas contenedores.\n");
                continue;
            }
            int id = generarIdUnico(raiz);
            if (id == -1) {
                printf("No hay IDs disponibles.\n");
                continue;
            }
            float peso = leerFlotante("Ingrese peso en toneladas: ");
            leerTexto("Ingrese puerto de destino: ", puerto, TAM_PUERTO);
            int estado = leerEntero("Estado (0=Recibido, 1=En almacenamiento, 2=Listo para embarque, 3=Despachado): ");
            if (estado < 0 || estado > 3) {
                printf("Estado no valido. Se asigna Recibido.\n");
                estado = 0;
            }
            Nodo *nuevo = crearNodo(id, peso, puerto, estado);
            if (nuevo == NULL) {
                printf("Error de memoria.\n");
                continue;
            }
            raiz = insertar(raiz, nuevo);
            printf("Contenedor registrado con ID: %d\n", id);
            mostrarContenedor(nuevo);
        } else if (opcion == 2) {
            int id = leerEntero("Ingrese ID a buscar: ");
            Nodo *encontrado = buscar(raiz, id);
            if (encontrado == NULL) {
                printf("No existe contenedor con ID %d.\n", id);
            } else {
                mostrarContenedor(encontrado);
            }
        } else if (opcion == 3) {
            int id = leerEntero("Ingrese ID a actualizar: ");
            Nodo *encontrado = buscar(raiz, id);
            if (encontrado == NULL) {
                printf("No existe contenedor con ID %d.\n", id);
            } else {
                int estado = leerEntero("Nuevo estado (0-3): ");
                if (estado < 0 || estado > 3) {
                    printf("Estado no valido.\n");
                } else {
                    encontrado->estado = estado;
                    printf("Estado actualizado.\n");
                    mostrarContenedor(encontrado);
                }
            }
        } else if (opcion == 4) {
            if (raiz == NULL) printf("Arbol vacio.\n");
            else preorden(raiz);
        } else if (opcion == 5) {
            if (raiz == NULL) printf("Arbol vacio.\n");
            else inorden(raiz);
        } else if (opcion == 6) {
            if (raiz == NULL) printf("Arbol vacio.\n");
            else postorden(raiz);
        } else if (opcion == 7) {
            printf("Total contenedores: %d\n", contarContenedores(raiz));
        } else if (opcion == 8) {
            printf("Peso total: %.2f toneladas\n", pesoTotal(raiz));
        } else if (opcion == 9) {
            int id = leerEntero("Ingrese ID a eliminar: ");
            int eliminado = 0;
            raiz = eliminar(raiz, id, &eliminado);
            if (eliminado) printf("Contenedor %d eliminado.\n", id);
            else printf("No existe contenedor con ID %d.\n", id);
        } else if (opcion == 10) {
            int minimo = leerEntero("Ingrese ID minimo: ");
            int maximo = leerEntero("Ingrese ID maximo: ");
            if (minimo > maximo) {
                printf("Intervalo no valido.\n");
            } else {
                int cantidad = 0;
                float peso = 0;
                consultarRango(raiz, minimo, maximo, &cantidad, &peso);
                printf("Cantidad en intervalo: %d | Peso acumulado: %.2f\n", cantidad, peso);
            }
        } else if (opcion == 11) {
            int id = leerEntero("Ingrese ID de referencia: ");
            Nodo *ant = predecesor(raiz, id);
            Nodo *sig = sucesor(raiz, id);
            printf("Anterior a %d: ", id);
            if (ant == NULL) printf("No existe.\n");
            else mostrarContenedor(ant);
            printf("Posterior a %d: ", id);
            if (sig == NULL) printf("No existe.\n");
            else mostrarContenedor(sig);
        } else if (opcion == 0) {
            printf("Liberando memoria y saliendo...\n");
        } else {
            printf("Opcion no valida.\n");
        }
    } while (opcion != 0);

    liberarArbol(raiz);
    printf("Memoria liberada correctamente.\n");
    return 0;
}