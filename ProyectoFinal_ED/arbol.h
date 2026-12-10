#ifndef ARBOL_H
#define ARBOL_H

#define TAM_PUERTO 50

typedef struct Nodo {
    int id;
    float peso;
    char puerto[TAM_PUERTO];
    int estado;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

Nodo *crearNodo(int id, float peso, const char *puerto, int estado);
Nodo *insertar(Nodo *raiz, Nodo *nuevo);
Nodo *buscar(Nodo *raiz, int id);
int existeId(Nodo *raiz, int id);
int generarIdUnico(Nodo *raiz);
void preorden(Nodo *raiz);
void inorden(Nodo *raiz);
void postorden(Nodo *raiz);
void liberarArbol(Nodo *raiz);
int contarContenedores(Nodo *raiz);
float pesoTotal(Nodo *raiz);
Nodo *eliminar(Nodo *raiz, int id, int *eliminado);
Nodo *encontrarMinimo(Nodo *raiz);
void consultarRango(Nodo *raiz, int minimo, int maximo, int *cantidad, float *peso);
Nodo *predecesor(Nodo *raiz, int id);
Nodo *sucesor(Nodo *raiz, int id);
const char *nombreEstado(int estado);
void mostrarContenedor(Nodo *nodo);

#endif