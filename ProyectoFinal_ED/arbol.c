#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arbol.h"

Nodo *crearNodo(int id, float peso, const char *puerto, int estado) {
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL) {
        return NULL;
    }
    nuevo->id = id;
    nuevo->peso = peso;
    strncpy(nuevo->puerto, puerto, TAM_PUERTO - 1);
    nuevo->puerto[TAM_PUERTO - 1] = '\0';
    nuevo->estado = estado;
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

Nodo *insertar(Nodo *raiz, Nodo *nuevo) {
    if (raiz == NULL) {
        return nuevo;
    }
    if (nuevo->id < raiz->id) {
        raiz->izq = insertar(raiz->izq, nuevo);
    } else if (nuevo->id > raiz->id) {
        raiz->der = insertar(raiz->der, nuevo);
    }
    return raiz;
}

Nodo *buscar(Nodo *raiz, int id) {
    if (raiz == NULL || raiz->id == id) {
        return raiz;
    }
    if (id < raiz->id) {
        return buscar(raiz->izq, id);
    }
    return buscar(raiz->der, id);
}

int existeId(Nodo *raiz, int id) {
    return buscar(raiz, id) != NULL;
}

int generarIdUnico(Nodo *raiz) {
    int id;
    int intentos = 0;
    do {
        id = (rand() % 100) + 1;
        intentos++;
        if (intentos > 1000) {
            return -1;
        }
    } while (existeId(raiz, id));
    return id;
}

void preorden(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    mostrarContenedor(raiz);
    preorden(raiz->izq);
    preorden(raiz->der);
}

void inorden(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    inorden(raiz->izq);
    mostrarContenedor(raiz);
    inorden(raiz->der);
}

void postorden(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    postorden(raiz->izq);
    postorden(raiz->der);
    mostrarContenedor(raiz);
}

void liberarArbol(Nodo *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberarArbol(raiz->izq);
    liberarArbol(raiz->der);
    free(raiz);
}

int contarContenedores(Nodo *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contarContenedores(raiz->izq) + contarContenedores(raiz->der);
}

float pesoTotal(Nodo *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return raiz->peso + pesoTotal(raiz->izq) + pesoTotal(raiz->der);
}

Nodo *encontrarMinimo(Nodo *raiz) {
    Nodo *actual = raiz;
    while (actual != NULL && actual->izq != NULL) {
        actual = actual->izq;
    }
    return actual;
}

Nodo *eliminar(Nodo *raiz, int id, int *eliminado) {
    if (raiz == NULL) {
        return NULL;
    }
    if (id < raiz->id) {
        raiz->izq = eliminar(raiz->izq, id, eliminado);
    } else if (id > raiz->id) {
        raiz->der = eliminar(raiz->der, id, eliminado);
    } else {
        *eliminado = 1;
        if (raiz->izq == NULL) {
            Nodo *temp = raiz->der;
            free(raiz);
            return temp;
        } else if (raiz->der == NULL) {
            Nodo *temp = raiz->izq;
            free(raiz);
            return temp;
        }
        Nodo *sucesor = encontrarMinimo(raiz->der);
        raiz->id = sucesor->id;
        raiz->peso = sucesor->peso;
        strcpy(raiz->puerto, sucesor->puerto);
        raiz->estado = sucesor->estado;
        int dummy = 0;
        raiz->der = eliminar(raiz->der, sucesor->id, &dummy);
    }
    return raiz;
}

void consultarRango(Nodo *raiz, int minimo, int maximo, int *cantidad, float *peso) {
    if (raiz == NULL) {
        return;
    }
    if (raiz->id > minimo) {
        consultarRango(raiz->izq, minimo, maximo, cantidad, peso);
    }
    if (raiz->id >= minimo && raiz->id <= maximo) {
        mostrarContenedor(raiz);
        (*cantidad)++;
        *peso += raiz->peso;
    }
    if (raiz->id < maximo) {
        consultarRango(raiz->der, minimo, maximo, cantidad, peso);
    }
}

Nodo *predecesor(Nodo *raiz, int id) {
    Nodo *resultado = NULL;
    Nodo *actual = raiz;
    while (actual != NULL) {
        if (id > actual->id) {
            resultado = actual;
            actual = actual->der;
        } else {
            actual = actual->izq;
        }
    }
    return resultado;
}

Nodo *sucesor(Nodo *raiz, int id) {
    Nodo *resultado = NULL;
    Nodo *actual = raiz;
    while (actual != NULL) {
        if (id < actual->id) {
            resultado = actual;
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
    return resultado;
}

const char *nombreEstado(int estado) {
    if (estado == 0) return "Recibido";
    if (estado == 1) return "En almacenamiento";
    if (estado == 2) return "Listo para embarque";
    if (estado == 3) return "Despachado";
    return "Desconocido";
}

void mostrarContenedor(Nodo *nodo) {
    if (nodo == NULL) {
        return;
    }
    printf("ID: %d | Peso: %.2f ton | Puerto: %s | Estado: %s\n",
        nodo->id, nodo->peso, nodo->puerto, nombreEstado(nodo->estado));
}