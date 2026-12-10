# Proyecto Final - Estructura de DatoS
## Sistema de Gestion de contenedores

Terminal maritima de Buenaventura.

**Carrera:** Ingenieria de Sistemas
**Integrante:** Jhon Maicon Moya Ismare - Individual
**Asignatura:** Estructura de Datos

## Archivos
-`main.c`: menu, interaccion con el usuario
-`arbol.h`: declaracion del ABB
-`arbol.c`: implementacion del ABB

## Compilacion
 gcc main.c arbol.c -o programa

 ## Ejecucion
 .\programa.exe
 ### Decision de recorridos
 -Preorden:Muestra la estructura del arbol.
 -Inorden:Genera el inventario ordenado por ID.
 -Postorden: Libera la memoria de forma segura.primero los hijos y al final el padre.

 ### Eliminacion (RF08)
 1. Hoja:se libera y se pone NULL.
 2. Un hijo:el hijo sube a ocupar el lugar del padre.
 3. Dos hijos:se copia el sucesor inorden y luego se elimina ese sucesor.