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


/* funcionamiento (Aldo) agreage una parte de vresgistrar ventas , reporte de ventas  */
void menu() {
    printf("\n===== STOCK MANAGER =====\n");
    printf("1. Registrar producto\n");
    printf("2. Consultar productos\n");
    printf("3. Buscar producto\n");
    printf("4. Actualizar producto\n");
    printf("5. Eliminar producto\n");
    printf("6. Registrar venta\n");
    printf("7. Reportes de ventas\n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");
}
int main() {
    menu();
    return 0;
}
