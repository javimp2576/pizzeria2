#include "napoli.h"
#include <iostream>
#include <cstdlib>
#include <limits>

using namespace std;

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pulsarEnter(const string& mensaje) {
    cout << mensaje;
    cin.get();
}

string generarFechaAleatoria() {
    int mes = 1 + rand() % 12;
    int maxDias = 31;
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        maxDias = 30;
    } else if (mes == 2) {
        maxDias = 28;
    }
    int dia = 1 + rand() % maxDias;

    string sDia = (dia < 10 ? "0" : "") + to_string(dia);
    string sMes = (mes < 10 ? "0" : "") + to_string(mes);
    return sDia + "-" + sMes + "-2026";
}

bool insertarCentroABB(NodoCentro*& raiz, int id, const string& localidad) {
    if (raiz == nullptr) {
        raiz = new NodoCentro;
        raiz->dato.id_centro = id;
        raiz->dato.localidad = localidad;
        raiz->dato.listaVentas = nullptr;
        raiz->listaVentas = nullptr;
        raiz->izq = nullptr;
        raiz->der = nullptr;
        return true;
    }
    if (id < raiz->dato.id_centro) {
        return insertarCentroABB(raiz->izq, id, localidad);
    } else if (id > raiz->dato.id_centro) {
        return insertarCentroABB(raiz->der, id, localidad);
    }
    return false;
}

NodoCentro* buscarCentro(NodoCentro* raiz, int id) {
    if (raiz == nullptr) return nullptr;
    if (id == raiz->dato.id_centro) return raiz;
    if (id < raiz->dato.id_centro) return buscarCentro(raiz->izq, id);
    return buscarCentro(raiz->der, id);
}

int contarCentros(NodoCentro* raiz) {
    if (raiz == nullptr) return 0;
    return 1 + contarCentros(raiz->izq) + contarCentros(raiz->der);
}

void recolectarIDs(NodoCentro* raiz, int* arrayIDs, int& indice) {
    if (raiz == nullptr) return;
    recolectarIDs(raiz->izq, arrayIDs, indice);
    arrayIDs[indice++] = raiz->dato.id_centro;
    recolectarIDs(raiz->der, arrayIDs, indice);
}

void agregarVentaAlFinal(Venta*& cabeza, Venta nuevaVenta) {
    Venta* nuevoNodo = new Venta(nuevaVenta);
    nuevoNodo->sig = nullptr;

    if (cabeza == nullptr) {
        cabeza = nuevoNodo;
    } else {
        Venta* aux = cabeza;
        while (aux->sig != nullptr) {
            aux = aux->sig;
        }
        aux->sig = nuevoNodo;
    }
}

void mostrarResumenArbolInorden(NodoCentro* raiz) {
    if (raiz == nullptr) return;
    mostrarResumenArbolInorden(raiz->izq);

    int totalVentas = 0;
    Venta* aux = raiz->listaVentas;
    while (aux != nullptr) {
        totalVentas++;
        aux = aux->sig;
    }

    cout << "ID: " << raiz->dato.id_centro
         << " | Localidad: " << raiz->dato.localidad
         << " | Ventas registradas: " << totalVentas << "\n";

    mostrarResumenArbolInorden(raiz->der);
}

void liberarListaVentas(Venta*& cabeza) {
    while (cabeza != nullptr) {
        Venta* aux = cabeza;
        cabeza = cabeza->sig;
        delete aux;
    }
}

void liberarArbolCompleto(NodoCentro*& raiz) {
    if (raiz == nullptr) return;
    liberarArbolCompleto(raiz->izq);
    liberarArbolCompleto(raiz->der);
    liberarListaVentas(raiz->listaVentas);
    raiz->dato.listaVentas = nullptr;
    delete raiz;
    raiz = nullptr;
}

void opcionInsertarCentro(NodoCentro*& raiz) {
    int id;
    string localidad;
    cout << "Introduzca el ID del nuevo centro (3 cifras, ej. 100-999): ";
    if (!(cin >> id)) {
        limpiarBuffer();
        cout << "ID invalido.\n";
        return;
    }
    limpiarBuffer();

    if (id < 100 || id > 999) {
        cout << "El ID debe ser un numero de 3 cifras.\n";
        return;
    }

    cout << "Introduzca la localidad: ";
    getline(cin, localidad);

    if (insertarCentroABB(raiz, id, localidad)) {
        cout << "Centro insertado correctamente.\n";
    } else {
        cout << "Error: Ya existe un centro con ese ID.\n";
    }
}

NodoCentro* encontrarMinimo(NodoCentro* nodo) {
    while (nodo && nodo->izq != nullptr) {
        nodo = nodo->izq;
    }
    return nodo;
}

NodoCentro* eliminarNodoABB(NodoCentro* raiz, int id, bool& eliminado) {
    if (raiz == nullptr) return nullptr;

    if (id < raiz->dato.id_centro) {
        raiz->izq = eliminarNodoABB(raiz->izq, id, eliminado);
    } else if (id > raiz->dato.id_centro) {
        raiz->der = eliminarNodoABB(raiz->der, id, eliminado);
    } else {
        eliminado = true;
        if (raiz->izq == nullptr) {
            NodoCentro* temp = raiz->der;
            liberarListaVentas(raiz->listaVentas);
            delete raiz;
            return temp;
        } else if (raiz->der == nullptr) {
            NodoCentro* temp = raiz->izq;
            liberarListaVentas(raiz->listaVentas);
            delete raiz;
            return temp;
        }
        NodoCentro* temp = encontrarMinimo(raiz->der);
        
        liberarListaVentas(raiz->listaVentas);
        raiz->dato = temp->dato;
        raiz->listaVentas = temp->listaVentas;
        
        temp->listaVentas = nullptr;
        temp->dato.listaVentas = nullptr;

        bool dummy = false;
        raiz->der = eliminarNodoABB(raiz->der, temp->dato.id_centro, dummy);
    }
    return raiz;
}

void opcionEliminarCentro(NodoCentro*& raiz) {
    int id;
    cout << "Introduzca el ID del centro a eliminar: ";
    if (!(cin >> id)) {
        limpiarBuffer();
        cout << "ID invalido.\n";
        return;
    }
    limpiarBuffer();

    bool eliminado = false;
    raiz = eliminarNodoABB(raiz, id, eliminado);
    if (eliminado) {
        cout << "Centro " << id << " y su lista de ventas eliminados correctamente.\n";
    } else {
        cout << "No se encontro ningun centro con ID " << id << ".\n";
    }
}

void opcionMostrarVentasCentro(NodoCentro* raiz) {
    int id;
    cout << "Introduzca el ID del centro: ";
    if (!(cin >> id)) {
        limpiarBuffer();
        cout << "ID invalido.\n";
        return;
    }
    limpiarBuffer();

    NodoCentro* centro = buscarCentro(raiz, id);
    if (centro == nullptr) {
        cout << "Centro no encontrado.\n";
        return;
    }

    cout << "\nVentas del centro " << centro->dato.id_centro << " (" << centro->dato.localidad << "):\n";
    if (centro->listaVentas == nullptr) {
        cout << "No hay ventas registradas en este centro.\n";
        return;
    }

    Venta* aux = centro->listaVentas;
    while (aux != nullptr) {
        cout << "Venta: " << aux->id_venta
             << " | Pizza: " << aux->cod_pizza
             << " (" << aux->categoria << ")"
             << " | Unidades: " << aux->unidades
             << " | Fecha: " << aux->fecha_venta << "\n";
        aux = aux->sig;
    }
}

Venta* buscarVentaEnArbol(NodoCentro* raiz, const string& idVenta, NodoCentro*& centroEncontrado) {
    if (raiz == nullptr) return nullptr;

    Venta* aux = raiz->listaVentas;
    while (aux != nullptr) {
        if (aux->id_venta == idVenta) {
            centroEncontrado = raiz;
            return aux;
        }
        aux = aux->sig;
    }

    Venta* izq = buscarVentaEnArbol(raiz->izq, idVenta, centroEncontrado);
    if (izq != nullptr) return izq;

    return buscarVentaEnArbol(raiz->der, idVenta, centroEncontrado);
}

void opcionBuscarVenta(NodoCentro* raiz) {
    string idVenta;
    cout << "Introduzca el ID de la venta (ej. V10000): ";
    getline(cin, idVenta);

    NodoCentro* centro = nullptr;
    Venta* v = buscarVentaEnArbol(raiz, idVenta, centro);

    if (v != nullptr && centro != nullptr) {
        cout << "\nVenta encontrada en el centro " << centro->dato.id_centro
             << " (" << centro->dato.localidad << "):\n";
        cout << "ID Venta: " << v->id_venta
             << " | Pizza: " << v->cod_pizza
             << " (" << v->categoria << ")"
             << " | Unidades: " << v->unidades
             << " | Fecha: " << v->fecha_venta << "\n";
    } else {
        cout << "La venta " << idVenta << " no existe en ningun centro.\n";
    }
}

Venta* desenlazarVenta(Venta*& cabeza, const string& idVenta) {
    Venta* actual = cabeza;
    Venta* anterior = nullptr;

    while (actual != nullptr) {
        if (actual->id_venta == idVenta) {
            if (anterior == nullptr) {
                cabeza = actual->sig;
            } else {
                anterior->sig = actual->sig;
            }
            actual->sig = nullptr;
            return actual;
        }
        anterior = actual;
        actual = actual->sig;
    }
    return nullptr;
}

Venta* extraerVentaDeArbol(NodoCentro* raiz, const string& idVenta, NodoCentro*& centroOrigen) {
    if (raiz == nullptr) return nullptr;

    Venta* extraida = desenlazarVenta(raiz->listaVentas, idVenta);
    if (extraida != nullptr) {
        raiz->dato.listaVentas = raiz->listaVentas;
        centroOrigen = raiz;
        return extraida;
    }

    extraida = extraerVentaDeArbol(raiz->izq, idVenta, centroOrigen);
    if (extraida != nullptr) return extraida;

    return extraerVentaDeArbol(raiz->der, idVenta, centroOrigen);
}

void opcionExtraerVenta(NodoCentro* raiz) {
    string idVenta;
    cout << "Introduzca el ID de la venta a eliminar: ";
    getline(cin, idVenta);

    NodoCentro* centroOrigen = nullptr;
    Venta* extraida = extraerVentaDeArbol(raiz, idVenta, centroOrigen);

    if (extraida != nullptr) {
        cout << "Venta " << extraida->id_venta << " eliminada del centro "
             << centroOrigen->dato.id_centro << ".\n";
        delete extraida;
    } else {
        cout << "La venta no existe. No se modifico ninguna estructura.\n";
    }
}

void opcionTrasladarVenta(NodoCentro* raiz) {
    string idVenta;
    int idDestino;

    cout << "Introduzca el ID de la venta a trasladar: ";
    getline(cin, idVenta);

    cout << "Introduzca el ID del centro de destino: ";
    if (!(cin >> idDestino)) {
        limpiarBuffer();
        cout << "ID de centro invalido.\n";
        return;
    }
    limpiarBuffer();

    NodoCentro* centroDestino = buscarCentro(raiz, idDestino);
    if (centroDestino == nullptr) {
        cout << "El centro de destino " << idDestino << " no existe. Operacion cancelada.\n";
        return;
    }

    NodoCentro* centroOrigen = nullptr;
    Venta* v = buscarVentaEnArbol(raiz, idVenta, centroOrigen);

    if (v == nullptr) {
        cout << "La venta " << idVenta << " no existe. Operacion cancelada.\n";
        return;
    }

    if (centroOrigen->dato.id_centro == centroDestino->dato.id_centro) {
        cout << "El centro de origen y destino son el mismo (" << idDestino << "). No se realizo el traslado.\n";
        return;
    }

    Venta* ventaMovida = desenlazarVenta(centroOrigen->listaVentas, idVenta);
    centroOrigen->dato.listaVentas = centroOrigen->listaVentas;

    ventaMovida->id_centro = idDestino;
    ventaMovida->sig = nullptr;

    if (centroDestino->listaVentas == nullptr) {
        centroDestino->listaVentas = ventaMovida;
    } else {
        Venta* aux = centroDestino->listaVentas;
        while (aux->sig != nullptr) {
            aux = aux->sig;
        }
        aux->sig = ventaMovida;
    }
    centroDestino->dato.listaVentas = centroDestino->listaVentas;

    cout << "Venta " << idVenta << " trasladada con exito del centro "
         << centroOrigen->dato.id_centro << " al centro " << idDestino << ".\n";
}

void recorrerEstadisticas(NodoCentro* raiz, int unidadesPorPizza[], int& totalVentasSistema,
                          int& maxPizzasCentro, int& idCentroMax, string& locCentroMax) {
    if (raiz == nullptr) return;

    recorrerEstadisticas(raiz->izq, unidadesPorPizza, totalVentasSistema, maxPizzasCentro, idCentroMax, locCentroMax);

    int ventasCentro = 0;
    int pizzasCentro = 0;
    Venta* aux = raiz->listaVentas;

    while (aux != nullptr) {
        ventasCentro++;
        pizzasCentro += aux->unidades;
        totalVentasSistema++;

        for (int i = 0; i < 8; i++) {
            if (CATALOGO[i].codigo == aux->cod_pizza) {
                unidadesPorPizza[i] += aux->unidades;
                break;
            }
        }
        aux = aux->sig;
    }

    cout << "Centro " << raiz->dato.id_centro << " (" << raiz->dato.localidad << ") -> "
         << "Ventas: " << ventasCentro << " | Pizzas vendidas: " << pizzasCentro << "\n";

    if (pizzasCentro > maxPizzasCentro) {
        maxPizzasCentro = pizzasCentro;
        idCentroMax = raiz->dato.id_centro;
        locCentroMax = raiz->dato.localidad;
    }

    recorrerEstadisticas(raiz->der, unidadesPorPizza, totalVentasSistema, maxPizzasCentro, idCentroMax, locCentroMax);
}

void opcionMostrarEstadisticas(NodoCentro* raiz) {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio. No hay centros ni ventas.\n";
        return;
    }

    int unidadesPorPizza[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int totalVentasSistema = 0;
    int maxPizzasCentro = -1;
    int idCentroMax = -1;
    string locCentroMax = "";

    cout << "\n--- ESTADISTICAS POR CENTRO ---\n";
    recorrerEstadisticas(raiz, unidadesPorPizza, totalVentasSistema, maxPizzasCentro, idCentroMax, locCentroMax);

    cout << "\n--- RESUMEN GLOBAL ---\n";
    if (totalVentasSistema == 0) {
        cout << "Total de ventas: 0 | Total de pizzas: 0\n";
        cout << "No es posible determinar la pizza mas vendida ni el centro lider porque no hay ventas.\n";
        return;
    }

    int maxUnidadesPizza = -1;
    int idxPizzaMax = 0;
    for (int i = 0; i < 8; i++) {
        if (unidadesPorPizza[i] > maxUnidadesPizza) {
            maxUnidadesPizza = unidadesPorPizza[i];
            idxPizzaMax = i;
        }
    }

    cout << "Pizza mas vendida: " << CATALOGO[idxPizzaMax].codigo
         << " (" << CATALOGO[idxPizzaMax].categoria << ") con "
         << maxUnidadesPizza << " unidades.\n";

    cout << "Centro con mas pizzas vendidas: Centro " << idCentroMax
         << " (" << locCentroMax << ") con " << maxPizzasCentro << " pizzas.\n";
}

void opcionGenerarNuevasVentas(NodoCentro* raiz, int& contadorVentasGlobal) {
    int numCentros = contarCentros(raiz);
    if (numCentros == 0) {
        cout << "No hay centros en el arbol para asignar ventas.\n";
        return;
    }

    int* idsExistentes = new int[numCentros];
    int indiceID = 0;
    recolectarIDs(raiz, idsExistentes, indiceID);

    Venta* ventasGeneradas = new Venta[N_VENTAS];

    cout << "\nGenerando nuevo lote de " << N_VENTAS << " ventas:\n";
    cout << "--------------------------------------------------\n";

    for (int i = 0; i < N_VENTAS; i++) {
        int idxCentro = rand() % numCentros;
        int idxPizza  = rand() % 8;
        int unidades  = 1 + rand() % 20;

        Venta v;
        v.id_centro   = idsExistentes[idxCentro];
        v.id_venta    = "V" + to_string(contadorVentasGlobal++);
        v.cod_pizza   = CATALOGO[idxPizza].codigo;
        v.categoria   = CATALOGO[idxPizza].categoria;
        v.unidades    = unidades;
        v.fecha_venta = generarFechaAleatoria();
        v.sig         = nullptr;

        ventasGeneradas[i] = v;

        cout << "Centro: " << v.id_centro
             << " | Venta: " << v.id_venta
             << " | Pizza: " << v.cod_pizza
             << " | Categoria: " << v.categoria
             << " | Unidades: " << v.unidades
             << " | Fecha: " << v.fecha_venta << "\n";
    }
    cout << "--------------------------------------------------\n";

    pulsarEnter("Pulse Enter para distribuir las nuevas ventas...");

    for (int i = 0; i < N_VENTAS; i++) {
        NodoCentro* destino = buscarCentro(raiz, ventasGeneradas[i].id_centro);
        if (destino != nullptr) {
            agregarVentaAlFinal(destino->listaVentas, ventasGeneradas[i]);
            destino->dato.listaVentas = destino->listaVentas;
        }
    }

    delete[] ventasGeneradas;
    delete[] idsExistentes;

    cout << "Nuevas ventas anadidas al final de cada centro.\n";
}
