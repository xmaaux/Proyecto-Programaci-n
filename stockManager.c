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



/* Guarda el inventario y avisa si ocurre un error. */
static void guardarOAvisar(const producto a[], int n) {
    if ( ! guardarInventario(a, n)) {
        puts("ERROR: no se pudo guardar productos.dat.")
    }
}
int main(void) {
    producto inventario[MAX_productos];
    int n = 0;
    int opcion = -1;
    int estado;
    
    if (!cargarInventario(inventario, &n)) {
        puts("ERROR: productos.dat no se pudo leer o esta dañado.");
        return EXIT_FAILURE;            /*no se sobrescribe el archivo */
    }
    
    do{
       mostrarMenu();
       estado = leerEntero("seleccione una opcion: ", 0, 9, &opcion);
       if (estado == -1) {
           break;                      /* fin de entrada (EOF) */
       }
       if (estado == 0) {
           puts("Entrada invalida: escriba un numero del 0 al 9.");
           continue;
       }
    
       switch (opcion) {
            case 1:
                if (registarProducto(inventario, &n)) {
                    guardarOAvisar(inventario, n);
                }
                break;
            case 2: listarProductos(inventario, n);  break; 
            case 3: menuBuscar(inventario, n);        break;
            case 4:
                if (menuActualizar(inventario, n)) {
                    guardarOavisar(inventario, n);
                }
                break;
            case 5:
                if (menuEliminar(inventario, &n)) {
                    guardarOAvisar(inventario, n);
                }
                break;
            case 6:
                if (ordenarProductos(inventario, n)) {
                    guardarOAvisar(inventario, n);
                }
                break;
            case 7: 
                if (registrarVenta(inventario, n)) {
                    guardarOAvisar(inventario, n);
                }
                break;
            case 8: mostrarHistorial();             break;
            case 9: generarReporte(inventario, n);  break;
            case 0: puts("Hasta pronto.");          break;
        }
    } while (opcion != 0);
    
    return EXIT_SUCCESS;
}
                
             
