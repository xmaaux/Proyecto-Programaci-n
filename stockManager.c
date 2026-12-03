#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define DIAS 7
#define CATEGORIAS 3

typedef struct {
    int codigo;
    char nombre[50];
    char categoria[20];
    float precio;
    int existencias;
} Producto;

typedef struct {
    int codigo;
    char categoria[20];
    int cantidad;
    float importe;
    char fecha[11];
} Venta;


/* FUNCIONES */
void menu();

void registrarProducto(Producto productos[], int *n);
void consultarProductos(Producto productos[], int n);
void buscarProducto(Producto productos[], int n);
void actualizarProducto(Producto productos[], int n);
void eliminarProducto(Producto productos[], int *n);
