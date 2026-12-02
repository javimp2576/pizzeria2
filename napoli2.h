#ifndef NAPOLI_H
#define NAPOLI_H

#include <string>

using namespace std;

#define N_CENTROS 10
#define N_VENTAS 30

struct PizzaInfo {
    string codigo;
    string categoria;
};

const PizzaInfo CATALOGO[8] = {
    {"PZ01", "Clasica"},
    {"PZ02", "Especial"},
    {"PZ03", "Vegetal"},
    {"PZ04", "Barbacoa"},
    {"PZ05", "Quesos"},
    {"PZ06", "Marinera"},
    {"PZ07", "Picante"},
    {"PZ08", "Infantil"}
};

const string LOCALIDADES_INICIALES[20] = {
    "Mostoles", "Alcala", "Leganes", "Fuenlabrada", "Getafe",
    "Alcorcon", "Torrejon", "Parla", "Alcobendas", "Coslada",
    "Pozuelo", "Rivas", "Valdemoro", "Majadahonda", "Aranjuez",
    "Arganda", "Boadilla", "Pinto", "Colmenar", "Tres Cantos"
};

struct Venta {
    int id_centro;
    string id_venta;
    string cod_pizza;
    string categoria;
    int unidades;
    string fecha_venta;
    Venta* sig;
};

struct Centro {
    int id_centro;
    string localidad;
    Venta* listaVentas;
};

struct NodoCentro {
    Centro dato;
    NodoCentro* izq;
    NodoCentro* der;
    Venta* listaVentas; 
};

void limpiarBuffer();
void pulsarEnter(const string& mensaje);
string generarFechaAleatoria();

bool insertarCentroABB(NodoCentro*& raiz, int id, const string& localidad);
NodoCentro* buscarCentro(NodoCentro* raiz, int id);
int contarCentros(NodoCentro* raiz);
void recolectarIDs(NodoCentro* raiz, int* arrayIDs, int& indice);
void mostrarResumenArbolInorden(NodoCentro* raiz);
void agregarVentaAlFinal(Venta*& cabeza, Venta nuevaVenta);
void liberarListaVentas(Venta*& cabeza);
void liberarArbolCompleto(NodoCentro*& raiz);

void opcionInsertarCentro(NodoCentro*& raiz);
void opcionEliminarCentro(NodoCentro*& raiz);
void opcionMostrarVentasCentro(NodoCentro* raiz);
void opcionBuscarVenta(NodoCentro* raiz);
void opcionExtraerVenta(NodoCentro* raiz);
void opcionTrasladarVenta(NodoCentro* raiz);
void opcionMostrarEstadisticas(NodoCentro* raiz);
void opcionGenerarNuevasVentas(NodoCentro* raiz, int& contadorVentasGlobal);

#endif
