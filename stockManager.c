#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include <float.h>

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

int leerLinea(const char *mensaje, char *destino, size_t tam);
int leerEntero(const char *mensaje, int minimo, int maximo, int *valor);
int leerPrecio(const char *mensaje, float *valor);

int buscarProducto(const Producto productos[], int n, int codigo);
int buscarPorNombre(const Producto productos[], int n, const char *nombre);
int codigoEnHistorial(int codigo);

int registrarProducto(Producto productos[], int *n);
void listarProductos(const Producto productos[], int n);
void menuBuscar(const Producto productos[], int n);
int menuActualizar(Producto productos[], int n);
int eliminarProducto(Producto productos[], int *n, int codigo);
int menuEliminar(Producto productos[], int *n);

static int seleccionarCategoria(char categoria[]);
static void mostrarProducto(const Producto *p);
static int confirmar(const char *mensaje);
static void mostrarMenu(void);

int leerLinea(const char *mensaje, char *destino, size_t tam) {
    size_t longitud;
    int c;

    if (tam == 0) {
        return 0;
    }

    printf("%s", mensaje);

    if (fgets(destino, (int)tam, stdin) == NULL) {
        return 0;
    }

    longitud = strlen(destino);

    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    return 1;
}

int leerEntero(const char *mensaje, int minimo, int maximo, int *valor) {
    char linea[64];
    char *fin;
    long numero;

    if (!leerLinea(mensaje, linea, sizeof linea)) {
        return -1;
    }

    errno = 0;
    numero = strtol(linea, &fin, 10);

    if (fin == linea || *fin != '\0' || errno == ERANGE ||
        numero < minimo || numero > maximo) {
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

int leerPrecio(const char *mensaje, float *valor) {
    char linea[64];
    char *fin;
    double numero;

    if (!leerLinea(mensaje, linea, sizeof linea)) {
        return -1;
    }

    errno = 0;
    numero = strtod(linea, &fin);

    if (fin == linea || *fin != '\0' || errno == ERANGE ||
        !isfinite(numero) || numero <= 0.0 || numero > 3.4e38) {
        return 0;
    }

    *valor = (float)numero;
    return 1;
}

int buscarProducto(const Producto productos[], int n, int codigo) {
    int i;

    for (i = 0; i < n; i++) {
        if (productos[i].codigo == codigo) {
            return i;
        }
    }

    return -1;
}

int buscarPorNombre(const Producto productos[], int n, const char *nombre) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(productos[i].nombre, nombre) == 0) {
            return i;
        }
    }

    return -1;
}

int codigoEnHistorial(int codigo) {
    FILE *archivo;
    char linea[160];
    char fecha[16];
    char categoria[32];
    int codigoVenta;
    int cantidad;
    double importe;

    archivo = fopen("ventas.txt", "r");
    if (archivo == NULL) {
        return 0;
    }

    while (fgets(linea, sizeof linea, archivo) != NULL) {
        if (sscanf(linea, "%15[^;];%d;%31[^;];%d;%lf",
                   fecha, &codigoVenta, categoria, &cantidad, &importe) == 5) {
            if (codigoVenta == codigo) {
                fclose(archivo);
                return 1;
            }
        }
    }

    fclose(archivo);
    return 0;
}

static int seleccionarCategoria(char categoria[]) {
    int opcion;
    int estado;

    printf("\nCategorias:\n");
    printf("1. Abarrotes\n");
    printf("2. Bebidas\n");
    printf("3. Limpieza\n");

    estado = leerEntero("Seleccione la categoria: ", 1, 3, &opcion);
    if (estado != 1) {
        return estado;
    }

    switch (opcion) {
        case 1:
            strcpy(categoria, "Abarrotes");
            break;
        case 2:
            strcpy(categoria, "Bebidas");
            break;
        case 3:
            strcpy(categoria, "Limpieza");
            break;
        default:
            return 0;
    }

    return 1;
}

static void mostrarProducto(const Producto *p) {
    printf("\nCodigo:      %d\n", p->codigo);
    printf("Nombre:      %s\n", p->nombre);
    printf("Categoria:   %s\n", p->categoria);
    printf("Precio:      $%.2f\n", p->precio);
    printf("Existencias: %d\n", p->existencias);
}

/* 1. REGISTRAR PRODUCTO */
int registrarProducto(Producto productos[], int *n) {
    Producto nuevo = {0};
    int estado;

    if (productos == NULL || n == NULL) {
        printf("Error interno: inventario no disponible.\n");
        return 0;
    }

    if (*n >= MAX) {
        printf("No se pueden registrar mas productos: inventario lleno.\n");
        return 0;
    }

    estado = leerEntero("Codigo del producto: ", 1, 2147483647,
                        &nuevo.codigo);
    if (estado != 1) {
        printf("Registro cancelado: codigo invalido o entrada finalizada.\n");
        return 0;
    }

    if (buscarProducto(productos, *n, nuevo.codigo) != -1 ||
        codigoEnHistorial(nuevo.codigo)) {
        printf("Error: ese codigo ya existe o aparece en el historial de ventas.\n");
        return 0;
    }

    if (!leerLinea("Nombre del producto: ", nuevo.nombre,
                   sizeof nuevo.nombre) || nuevo.nombre[0] == '\0') {
        printf("Registro cancelado: nombre vacio o entrada finalizada.\n");
        return 0;
    }

    estado = seleccionarCategoria(nuevo.categoria);
    if (estado != 1) {
        printf("Registro cancelado: categoria invalida.\n");
        return 0;
    }

    estado = leerPrecio("Precio del producto: $", &nuevo.precio);
    if (estado != 1) {
        printf("Registro cancelado: el precio debe ser mayor que cero.\n");
        return 0;
    }

    estado = leerEntero("Existencias iniciales: ", 0, 2147483647,
                        &nuevo.existencias);
    if (estado != 1) {
        printf("Registro cancelado: existencias invalidas.\n");
        return 0;
    }

    productos[*n] = nuevo;
    (*n)++;

    printf("\nProducto registrado correctamente.\n");
    return 1;
}

/* 2. CONSULTAR TODOS LOS PRODUCTOS */
void listarProductos(const Producto productos[], int n) {
    int i;

    if (n == 0) {
        printf("\nEl inventario esta vacio.\n");
        return;
    }

    printf("\n%-8s %-24s %-14s %10s %12s\n",
           "CODIGO", "NOMBRE", "CATEGORIA", "PRECIO", "EXISTENCIAS");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-8d %-24.24s %-14s $%9.2f %12d\n",
               productos[i].codigo,
               productos[i].nombre,
               productos[i].categoria,
               productos[i].precio,
               productos[i].existencias);
    }

    printf("\nTotal de productos activos: %d\n", n);
}

void menuBuscar(const Producto productos[], int n) {
    int opcion;
    int codigo;
    int indice;
    char nombre[50];
    int estado;

    if (n == 0) {
printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\n¿Cómo quieres buscar tu producto?\n");
    printf("1. Buscar por codigo\n");
    printf("2. Buscar por nombre\n");

    estado = leerEntero("Seleccione una opcion: ", 1, 2, &opcion);
    if (estado != 1) {
        printf("Busqueda cancelada.\n");
        return;
    }

    if (opcion == 1) {
        estado = leerEntero("Codigo a buscar: ", 1, 2147483647, &codigo);
        if (estado != 1) {
            printf("Busqueda cancelada: codigo invalido.\n");
            return;
        }

        indice = buscarProducto(productos, n, codigo);
    } else {
        if (!leerLinea("Nombre exacto a buscar: ", nombre, sizeof nombre) ||
            nombre[0] == '\0') {
            printf("Busqueda cancelada: nombre invalido.\n");
            return;
        }

        indice = buscarPorNombre(productos, n, nombre);
    }

    if (indice == -1) {
        printf("No se encontro el producto.\n");
    } else {
        printf("\nProducto encontrado:\n");
        mostrarProducto(&productos[indice]);
    }
}

int menuActualizar(Producto productos[], int n) {
    int codigo;
    int indice;
    int opcion;
    int estado;
    Producto temporal;
    char nuevoNombre[50];
    char nuevaCategoria[20];
    float nuevoPrecio;
    int nuevasExistencias;

    if (n == 0) {
        printf("\nNo hay productos para actualizar.\n");
        return 0;
    }

    estado = leerEntero("Codigo del producto que desea actualizar: ",
                        1, 2147483647, &codigo);
    if (estado != 1) {
        printf("Actualizacion cancelada.\n");
        return 0;
    }

    indice = buscarProducto(productos, n, codigo);
    if (indice == -1) {
        printf("No se encontro el producto.\n");
        return 0;
    }

    temporal = productos[indice];

    printf("\nProducto actual:\n");
    mostrarProducto(&temporal);

    printf("\nQue dato desea modificar?\n");
    printf("1. Nombre\n");
    printf("2. Categoria\n");
    printf("3. Precio\n");
    printf("4. Existencias\n");
    printf("5. Cancelar\n");

    estado = leerEntero("Seleccione una opcion: ", 1, 5, &opcion);
    if (estado != 1 || opcion == 5) {
        printf("Actualizacion cancelada.\n");
        return 0;
    }

    switch (opcion) {
        case 1:
            if (!leerLinea("Nuevo nombre: ", nuevoNombre,
                           sizeof nuevoNombre) || nuevoNombre[0] == '\0') {
                printf("Nombre invalido. No se realizaron cambios.\n");
                return 0;
            }
            strcpy(temporal.nombre, nuevoNombre);
            break;

        case 2:
            estado = seleccionarCategoria(nuevaCategoria);
            if (estado != 1) {
                printf("Categoria invalida. No se realizaron cambios.\n");
                return 0;
            }
            strcpy(temporal.categoria, nuevaCategoria);
            break;

        case 3:
            estado = leerPrecio("Nuevo precio: $", &nuevoPrecio);
            if (estado != 1) {
                printf("Precio invalido. No se realizaron cambios.\n");
                return 0;
            }
            temporal.precio = nuevoPrecio;
            break;

        case 4:
            estado = leerEntero("Nuevas existencias: ", 0, 2147483647,
                                &nuevasExistencias);
            if (estado != 1) {
                printf("Existencias invalidas. No se realizaron cambios.\n");
                return 0;
            }
            temporal.existencias = nuevasExistencias;
            break;

        default:
            return 0;
    }

    productos[indice] = temporal;
    printf("\nProducto actualizado correctamente.\n");
    return 1;
}

static int confirmar(const char *mensaje) {
    char respuesta[16];

    if (!leerLinea(mensaje, respuesta, sizeof respuesta)) {
        return 0;
    }

    return strcmp(respuesta, "s") == 0 ||
           strcmp(respuesta, "S") == 0 ||
           strcmp(respuesta, "si") == 0 ||
           strcmp(respuesta, "SI") == 0;
}

int eliminarProducto(Producto productos[], int *n, int codigo) {
    int indice;
    int i;

    if (productos == NULL || n == NULL || *n < 0 || *n > MAX) {
        return 0;
    }

    indice = buscarProducto(productos, *n, codigo);
    if (indice == -1) {
return 0;
    }

    for (i = indice; i < *n - 1; i++) {
        productos[i] = productos[i + 1];
    }

    (*n)--;
    return 1;
}

int menuEliminar(Producto productos[], int *n) {
    int codigo;
    int indice;
    int estado;

    if (n == NULL || *n == 0) {
        printf("\nNo hay productos para eliminar.\n");
        return 0;
    }

    estado = leerEntero("Codigo del producto que desea eliminar: ",
                        1, 2147483647, &codigo);
    if (estado != 1) {
        printf("Eliminacion cancelada.\n");
        return 0;
    }

    indice = buscarProducto(productos, *n, codigo);
    if (indice == -1) {
        printf("No se encontro el producto.\n");
        return 0;
    }

    printf("\nProducto seleccionado:\n");
    mostrarProducto(&productos[indice]);

    if (!confirmar("\nConfirma la eliminacion? (s/n): ")) {
        printf("El producto no fue eliminado.\n");
        return 0;
    }

    if (!eliminarProducto(productos, n, codigo)) {
        printf("No se pudo eliminar el producto.\n");
        return 0;
    }

    printf("Producto eliminado correctamente.\n");
    printf("El historial de ventas permanece sin cambios.\n");
    return 1;
}

/* PARTE 3 - ALDO */

/* Ordenamiento por precio */
void ordenarPorPrecio(Producto a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j].precio > a[j + 1].precio) {
                Producto temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}
/* Ordenamiento por nombre */
void ordenarPorNombre(Producto a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            if (strcmp(a[j].nombre, a[menor].nombre) < 0) {
                menor = j;
            }
        }

        Producto temp = a[i];
        a[i] = a[menor];
        a[menor] = temp;
    }
}
/* Ordenamiento por existencias */
void ordenarPorExistencias(Producto a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j].existencias > a[j + 1].existencias) {
                Producto temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}
/* Menu de ordenamiento */
int ordenarProductos(Producto a[], int n) {
    int opcion;

    if (n == 0) {
        printf("Inventario vacio.\n");
        return 0;
    }

    printf("\n1. Ordenar por precio\n");
    printf("2. Ordenar por nombre\n");
    printf("3. Ordenar por existencias\n");

    if (leerEntero("Seleccione una opcion: ", 1, 3, &opcion) != 1) {
        printf("Opcion invalida.\n");
        return 0;
    }

    switch (opcion) {
        case 1:
            ordenarPorPrecio(a, n);
            break;

        case 2:
            ordenarPorNombre(a, n);
            break;

        case 3:
            ordenarPorExistencias(a, n);
            break;
    }

    listarProductos(a, n);
    return 1;
}
/* Descontar existencias */
int descontarStock(Producto *p, int cantidad) {
    if (p == NULL || cantidad <= 0 || cantidad > p->existencias) {
        return 0;
    }

    p->existencias -= cantidad;
    return 1;
}
/* Validar fecha de venta */
int fechaValida(const char *fecha) {
    int anio, mes, dia;
    int dias[] = {31, 28, 31, 30, 31, 30,
                  31, 31, 30, 31, 30, 31};

    if (strlen(fecha) != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 &&
            (fecha[i] < '0' || fecha[i] > '9')) {
            return 0;
        }
    }

    if (sscanf(fecha, "%d-%d-%d", &anio, &mes, &dia) != 3) {
        return 0;
    }

    if (anio < 1 || mes < 1 || mes > 12) {
        return 0;
    }

    if (anio % 400 == 0 || (anio % 4 == 0 && anio % 100 != 0)) {
        dias[1] = 29;
    }

    return dia >= 1 && dia <= dias[mes - 1];
}
/* Registro de ventas */
int registrarVenta(Producto a[], int n, Venta *v) {
    int indice;
    char fecha[64];

    if (n == 0) {
        printf("Inventario vacio.\n");
        return 0;
    }

    if (leerEntero("Codigo: ", 1, 2147483647, &v->codigo) != 1) {
        return 0;
    }

    indice = buscarProducto(a, n, v->codigo);

    if (indice < 0) {
        printf("Producto no encontrado.\n");
        return 0;
    }

    if (a[indice].existencias <= 0) {
        printf("Producto agotado.\n");
        return 0;
    }

    if (leerEntero("Cantidad: ", 1, a[indice].existencias,
                   &v->cantidad) != 1) {
        printf("Cantidad invalida.\n");
        return 0;
    }

    if (!leerLinea("Fecha (AAAA-MM-DD): ", fecha, sizeof fecha)
        || !fechaValida(fecha)) {
        printf("Fecha invalida.\n");
        return 0;
    }

    strcpy(v->fecha, fecha);
    strcpy(v->categoria, a[indice].categoria);

    double importe = (double)a[indice].precio * v->cantidad;

    if (importe > FLT_MAX) {
        printf("Importe fuera de rango.\n");
        return 0;
    }

    v->importe = (float)importe;

    if (!descontarStock(&a[indice], v->cantidad)) {
        return 0;
    }

    printf("Importe total: $%.2f\n", v->importe);

    return 1;
}

/* FIN ALDO */
static void mostrarMenu(void) {
    printf("\nTienda los Pa'\n");
    printf("1. Registrar producto\n");
    printf("2. Consultar productos\n");
    printf("3. Buscar producto\n");
    printf("4. Actualizar producto\n");
    printf("5. Eliminar producto\n");
    printf("0. Salir\n");
}

int main(void) {
    Producto inventario[MAX] = {0};
    int n = 0;
    int opcion = -1;
    int estado;

    do {
        mostrarMenu();
        estado = leerEntero("Seleccione una opcion: ", 0, 5, &opcion);

        if (estado == -1) {
            printf("\nFin de la entrada. Hasta pronto.\n");
            break;
        }

        if (estado == 0) {
            printf("Entrada invalida. Escriba un numero del 0 al 5.\n");
            continue;
        }

        switch (opcion) {
            case 1:
                registrarProducto(inventario, &n);
                break;
            case 2:
                listarProductos(inventario, n);
                break;
            case 3:
                menuBuscar(inventario, n);
                break;
            case 4:
                menuActualizar(inventario, n);
                break;
            case 5:
                menuEliminar(inventario, &n);
                break;
            case 0:
                printf("Hasta pronto.\n");
                break;
        }
    } while (opcion != 0);

    return EXIT_SUCCESS;
}
