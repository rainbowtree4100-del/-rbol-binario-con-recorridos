#include <iostream>
#include <cstdlib> // Necesaria para usar rand() (números aleatorios) y srand()
#include <ctime>   // Necesaria para usar time() y darle una "semilla" al generador aleatorio
#include <map>     // Estructura de datos que guarda pares [clave, valor] (ideal para frecuencias)
#include <iomanip> // Permite dar formato a la salida de texto (ej. setw() para alinear tablas)
#include <climits> // Contiene constantes de límites, como INT_MAX (el valor máximo de un entero)

using namespace std;

/* ============================================================================
   1. DEFINICIÓN DE LA ESTRUCTURA DEL ÁRBOL
   ============================================================================ */
// Un árbol binario se compone de "Nodos". Cada nodo guarda un dato y tiene 
// dos "brazos" (punteros) que apuntan a sus hijos izquierdo y derecho.
struct Nodo {
    int dato;      // El valor numérico que guarda el nodo
    Nodo* izq;     // Puntero al hijo izquierdo (valores menores)
    Nodo* der;     // Puntero al hijo derecho (valores mayores)
    
    // Constructor: Se ejecuta automáticamente al crear un nuevo nodo.
    // Inicializa el nodo con el valor que le pasemos y deja los hijos vacíos (NULL).
    Nodo(int valor) {
        dato = valor;
        izq = NULL; 
        der = NULL;
    }
};

/* ============================================================================
   2. OPERACIONES BÁSICAS DEL ÁRBOL
   ============================================================================ */

// Función para insertar un valor en el árbol. 
// Usamos "Nodo*& raiz" (paso por referencia) para poder modificar el árbol original.
void insertar(Nodo*& raiz, int valor) {
    // CASO BASE: Si llegamos a un espacio vacío, ahí creamos e insertamos el nuevo nodo.
    if (raiz == NULL) {
        raiz = new Nodo(valor);
        return;
    }
    
    // REGLA DEL ÁRBOL DE BÚSQUEDA BINARIA (BST):
    // Si el valor es menor que el nodo actual, nos vamos por la rama izquierda.
    if (valor < raiz->dato) {
        insertar(raiz->izq, valor);
    } 
    // Si el valor es mayor, nos vamos por la rama derecha.
    else if (valor > raiz->dato) {
        insertar(raiz->der, valor);
    }
    // Nota: Si el valor es igual, lo ignoramos (no permitimos duplicados en este ejemplo).
}

// Función recursiva que viaja por todo el árbol para buscar las "hojas" y medir su profundidad.
// Recibe minNivel y maxNivel por referencia (&) para actualizarlos globalmente.
void calcularNivelesHojas(Nodo* raiz, int nivelActual, int& minNivel, int& maxNivel) {
    // Si el nodo está vacío, simplemente regresamos (no hay nada que contar).
    if (raiz == NULL) return;

    // CONDICIÓN DE HOJA: Un nodo es una hoja si NO tiene hijos (ambos son NULL).
    if (raiz->izq == NULL && raiz->der == NULL) {
        // Comparamos el nivel donde encontramos esta hoja con los récords que llevamos.
        if (nivelActual < minNivel) minNivel = nivelActual;
        if (nivelActual > maxNivel) maxNivel = nivelActual;
        return; // Terminamos con esta rama.
    }

    // Si no es hoja, seguimos bajando. Al bajar, aumentamos el nivelActual en +1.
    calcularNivelesHojas(raiz->izq, nivelActual + 1, minNivel, maxNivel);
    calcularNivelesHojas(raiz->der, nivelActual + 1, minNivel, maxNivel);
}

// Los árboles dinámicos usan memoria RAM. Esta función destruye el árbol de abajo 
// hacia arriba para liberar esa memoria y que no colapse la computadora al repetir 50 veces.
void liberarArbol(Nodo* raiz) {
    if (raiz == NULL) return;
    liberarArbol(raiz->izq); // Primero borra todo el lado izquierdo
    liberarArbol(raiz->der); // Luego borra todo el lado derecho
    delete raiz;             // Finalmente destruye el nodo padre
}

/* ============================================================================
   3. RECORRIDOS DEL ÁRBOL (PUNTO 4 DEL MENÚ)
   ============================================================================ */

// PRE-ORDEN: Raíz -> Izquierda -> Derecha
void preOrden(Nodo* raiz) {
    if (raiz == NULL) return;
    cout << raiz->dato << " "; // Imprime la raíz primero
    preOrden(raiz->izq);
    preOrden(raiz->der);
}

// IN-ORDEN: Izquierda -> Raíz -> Derecha (¡Esto imprime los números ordenados de menor a mayor!)
void inOrden(Nodo* raiz) {
    if (raiz == NULL) return;
    inOrden(raiz->izq);
    cout << raiz->dato << " "; // Imprime la raíz en el medio
    inOrden(raiz->der);
}

// POST-ORDEN: Izquierda -> Derecha -> Raíz
void postOrden(Nodo* raiz) {
    if (raiz == NULL) return;
    postOrden(raiz->izq);
    postOrden(raiz->der);
    cout << raiz->dato << " "; // Imprime la raíz al final
}

/* ============================================================================
   4. LÓGICA DEL EXPERIMENTO Y MENÚ
   ============================================================================ */

void ejecutarExperimento() {
    cout << "\n--- Ejecutando Experimento (50 iteraciones) ---\n";
    
    // Inicializar la semilla para los números aleatorios
    srand(time(NULL));

    map<int, int> frecuenciasDiferencia;

    for (int i = 0; i < 50; ++i) {
        Nodo* raiz = NULL;

        // Generar e insertar 100 números aleatorios (entre 1 y 1000)
        for (int j = 0; j < 15; ++j) {
            int numeroAleatorio = (rand() % 1000) + 1;
            insertar(raiz, numeroAleatorio);
        }

        int minNivel = INT_MAX;
        int maxNivel = 0;

        calcularNivelesHojas(raiz, 0, minNivel, maxNivel);

        // --- ESTO ES LO QUE FALTABA ---
        // Imprimir los niveles máximo y mínimo de cada uno de los 50 árboles
        cout << "Iteracion " << i + 1 
             << " -> Nivel Maximo: " << maxNivel 
             << " | Nivel Minimo: " << minNivel << "\n";
        // ------------------------------

        int diferencia = maxNivel - minNivel;
        frecuenciasDiferencia[diferencia]++;

        liberarArbol(raiz);
    }

    // Imprimir la tabla de resultados
    cout << "\n------------------------------------------\n";
    cout << "| Diferencia (Max - Min) | Frecuencia    |\n";
    cout << "------------------------------------------\n";
    
    map<int, int>::iterator it;
    for (it = frecuenciasDiferencia.begin(); it != frecuenciasDiferencia.end(); ++it) {
        cout << "| " << setw(22) << left << it->first 
             << "| " << setw(13) << left << it->second << " |\n";
    }
    cout << "------------------------------------------\n";
}

void probarRecorridos() {
    cout << "\n--- Recorridos de un Arbol Aleatorio (100 nodos) ---\n";
    Nodo* raizDemo = NULL;
    
    // Inicializar la semilla para asegurar números diferentes cada vez
    srand(time(NULL)); 
    
    // Generar e insertar 100 números aleatorios entre 1 y 1000
    for(int i = 0; i < 15; i++) {
        int numeroAleatorio = (rand() % 1000) + 1;
        insertar(raizDemo, numeroAleatorio);
    }
    cout << "Arbol de prueba de 100 nodos generado exitosamente.\n\n";

    // Imprimir los recorridos
    cout << "========================================================\n";
    cout << "RECORRIDO PRE-ORDEN (Raiz -> Izq -> Der): \n";
    cout << "========================================================\n";
    preOrden(raizDemo);
    cout << "\n\n";

    cout << "========================================================\n";
    cout << "RECORRIDO IN-ORDEN (Izq -> Raiz -> Der) [Ordenado]: \n";
    cout << "========================================================\n";
    inOrden(raizDemo);
    cout << "\n\n";

    cout << "========================================================\n";
    cout << "RECORRIDO POST-ORDEN (Izq -> Der -> Raiz): \n";
    cout << "========================================================\n";
    postOrden(raizDemo);
    cout << "\n\n";

    // Limpiar memoria
    liberarArbol(raizDemo);
}

/* ============================================================================
   5. FUNCIÓN PRINCIPAL (MAIN)
   ============================================================================ */
int main() {
    int opcion;

    // Bucle do-while: Muestra el menú una y otra vez hasta que el usuario teclee 0.
    do {
        cout << "\n====== MENU PRINCIPAL ======\n";
        cout << "3. Ejecutar experimento de arboles (100 nodos, 50 veces)\n";
        cout << "4. Implementar e imprimir recorridos de arboles binarios\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        
        cin >> opcion; // Leer la opción del usuario

        // Switch para dirigir al programa a la función correspondiente
        switch (opcion) {
            case 3:
                ejecutarExperimento();
                break;
            case 4:
                probarRecorridos();
                break;
            case 0:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    return 0; // Termina el programa correctamente
}
