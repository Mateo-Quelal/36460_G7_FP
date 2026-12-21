#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "INVENTARIO_VENTAS"
#define ARCHIVO "INVENTARIO_VENTAS/CIERRE_CAJA.txt"
#define NUM_PRODUCTOS 9

typedef struct {
    char nombre[30];
    int stockInicial;
    int stockActual;
    float precioUnitario;
} Producto;

void crearCarpeta(void);
void limpiarBuffer(void);
void cargarInventario(Producto productos[]);
void registrarVentas(Producto productos[], float *gananciasTotales,
                     int *pilsenerSueltas, int *combosPilsener, int *javasPilsener,
                     int *clubSueltas, int *combosClub, int *javasClub);
void verReporteYGuardar(Producto productos[], float gananciasTotales,
                        int pilsenerSueltas, int combosPilsener, int javasPilsener,
                        int clubSueltas, int combosClub, int javasClub);
void leerHistorial(void);
void actualizarProducto(Producto productos[]);
void eliminarHistorial(void);

int main() {
    Producto productos[NUM_PRODUCTOS] = {
        {"Cerveza Pilsener 1lt",    0, 0, 3.50},
        {"Cerveza Club 850ml",      0, 0, 4.00},
        {"Cerveza Corona Six Pack", 0, 0, 12.00},
        {"Pilsener Lata Six Pack",  0, 0, 12.00},
        {"Whisky Old Times",        0, 0, 25.00},
        {"Agua",                    0, 0, 1.00},
        {"Funda Chicles",           0, 0, 0.50},
        {"Chupetes",                0, 0, 0.50},
        {"Cigarrillo Marlboro",     0, 0, 0.50}
    };

    float gananciasTotales = 0.0;
    int pilsenerSueltas = 0, combosPilsener = 0, javasPilsener = 0;
    int clubSueltas = 0, combosClub = 0, javasClub = 0;
    int opcionMenu = 0;

    crearCarpeta();

    do {
        system("cls");
        printf("=================================================================\n");
        printf("                  SISTEMA DE INVENTARIO Y VENTAS                 \n");
        printf("=================================================================\n");
        printf("1. Inventario Inicial (Ingreso por javas, packs y cajas)\n");
        printf("2. Registrar Ventas (Modo Caja Continua)\n");
        printf("3. Ver Cierre de Caja, Desglose y Guardar\n");
        printf("4. Leer Historial de Cierres (Archivo)\n");
        printf("5. Actualizar Stock o Precio de un Producto\n");
        printf("6. Eliminar Archivo de Historial\n");
        printf("7. Salir\n");
        printf("-----------------------------------------------------------------\n");
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcionMenu) != 1) {
            opcionMenu = 0;
        }
        limpiarBuffer();

        switch (opcionMenu) {
            case 1:
                cargarInventario(productos);
                gananciasTotales = 0.0;
                pilsenerSueltas = 0; combosPilsener = 0; javasPilsener = 0;
                clubSueltas = 0; combosClub = 0; javasClub = 0;
                break;
            case 2:
                registrarVentas(productos, &gananciasTotales,
                                &pilsenerSueltas, &combosPilsener, &javasPilsener,
                                &clubSueltas, &combosClub, &javasClub);
                break;
            case 3:
                verReporteYGuardar(productos, gananciasTotales,
                                   pilsenerSueltas, combosPilsener, javasPilsener,
                                   clubSueltas, combosClub, javasClub);
                break;
            case 4:
                leerHistorial();
                break;
            case 5:
                actualizarProducto(productos);
                break;
            case 6:
                eliminarHistorial();
                break;
            case 7:
                system("cls");
                printf("Cerrando sistema. Buen trabajo!\n");
                break;
            default:
                printf("\n[ERROR] Opcion incorrecta. Intente de nuevo.\n\n");
                system("pause");
        }
    } while (opcionMenu != 7);

    return 0;
}

void crearCarpeta(void) {
    _mkdir(CARPETA);
}

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void cargarInventario(Producto productos[]) {
    int i, cantidad, totalUnidades;
    system("cls");
    printf("=================================================================\n");
    printf("               INGRESO DE INVENTARIO INICIAL DEL DIA             \n");
    printf("=================================================================\n\n");

    for (i = 0; i < NUM_PRODUCTOS; i++) {
        if (i == 0) printf("Cantidad de JAVAS de Pilsener 1lt (12 bot. c/u): ");
        else if (i == 1) printf("Cantidad de JAVAS de Club 850ml (12 bot. c/u):   ");
        else if (i == 5) printf("Cantidad de PACKS de Agua (12 bot. c/u):         ");
        else if (i == 7) printf("Cantidad de FUNDAS de Chupetes (24 u. c/u):      ");
        else if (i == 8) printf("Cantidad de CAJAS de Cigarrillos (20 u. c/u):    ");
        else printf("Cantidad inicial de %-29s: ", productos[i].nombre);

        if (scanf("%d", &cantidad) != 1 || cantidad < 0) cantidad = 0;
        limpiarBuffer();

        if (i == 0 || i == 1 || i == 5) {
            totalUnidades = cantidad * 12;
            printf("   -> Registradas: %d botellas en inventario.\n\n", totalUnidades);
        } else if (i == 7) {
            totalUnidades = cantidad * 24;
            printf("   -> Registrados: %d chupetes en inventario.\n\n", totalUnidades);
        } else if (i == 8) {
            totalUnidades = cantidad * 20;
            printf("   -> Registrados: %d cigarrillos en inventario.\n\n", totalUnidades);
        } else {
            totalUnidades = cantidad;
        }

        productos[i].stockInicial = totalUnidades;
        productos[i].stockActual = totalUnidades;
    }

    printf("\n[OK] Inventario inicial convertido y cargado correctamente.\n\n");
    system("pause");
}

void registrarVentas(Producto productos[], float *gananciasTotales,
                     int *pilsenerSueltas, int *combosPilsener, int *javasPilsener,
                     int *clubSueltas, int *combosClub, int *javasClub) {
    int opcionVenta = -1, cantidad = 0, i;
    float cuentaActual = 0.0;

    do {
        system("cls");
        printf("=================================================================\n");
        printf("                CAJA - REGISTRO CONTINUO DE VENTAS               \n");
        printf("=================================================================\n");

        for (i = 0; i < NUM_PRODUCTOS; i++) {
            printf(" %2d. %-28s ($%5.2f) | Disp: %d\n",
                   i + 1, productos[i].nombre, productos[i].precioUnitario, productos[i].stockActual);
        }
        printf(" 10. COMBO Pilsener 1lt           (3 x $11.00)\n");
        printf(" 11. COMBO Club 850ml             (3 x $12.00)\n");
        printf(" 12. JAVA Pilsener Completa       (12 x $48.00)\n");
        printf(" 13. JAVA Club Completa           (12 x $49.00)\n");
        printf(" 14. CAJA Cigarrillo Marlboro     (20 x $ 6.00)\n");
        printf("-----------------------------------------------------------------\n");
        printf(" 15. Nuevo Cliente (Reiniciar cuenta de pantalla)\n");
        printf("  0. Terminar y volver al menu principal\n");
        printf("=================================================================\n");
        printf(" SUBTOTAL CLIENTE ACTUAL: $%.2f\n", cuentaActual);
        printf("=================================================================\n");
        printf("Ingrese opcion: ");
        if (scanf("%d", &opcionVenta) != 1) opcionVenta = -1;
        limpiarBuffer();

        if (opcionVenta >= 1 && opcionVenta <= NUM_PRODUCTOS) {
            int idx = opcionVenta - 1;
            printf("Cantidad de %s: ", productos[idx].nombre);
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            if (cantidad > 0 && cantidad <= productos[idx].stockActual) {
                productos[idx].stockActual -= cantidad;
                float subtotal = cantidad * productos[idx].precioUnitario;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                if (idx == 0) *pilsenerSueltas += cantidad;
                if (idx == 1) *clubSueltas += cantidad;
                printf("\n[AGREGADO] +%d %s ($%.2f)\n", cantidad, productos[idx].nombre, subtotal);
            } else {
                printf("\n[ERROR] Stock insuficiente (quedan %d) o cantidad invalida.\n", productos[idx].stockActual);
            }
            system("pause");
        } else if (opcionVenta == 10) {
            printf("Cantidad de COMBOS Pilsener (3x$11): ");
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            int botellas = cantidad * 3;
            if (cantidad > 0 && botellas <= productos[0].stockActual) {
                productos[0].stockActual -= botellas;
                float subtotal = cantidad * 11.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                *combosPilsener += cantidad;
                printf("\n[AGREGADO] +%d Combo(s) Pilsener ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes botellas de Pilsener.\n");
            }
            system("pause");
        } else if (opcionVenta == 11) {
            printf("Cantidad de COMBOS Club (3x$12): ");
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            int botellas = cantidad * 3;
            if (cantidad > 0 && botellas <= productos[1].stockActual) {
                productos[1].stockActual -= botellas;
                float subtotal = cantidad * 12.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                *combosClub += cantidad;
                printf("\n[AGREGADO] +%d Combo(s) Club ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes botellas de Club.\n");
            }
            system("pause");
        } else if (opcionVenta == 12) {
            printf("Cantidad de JAVAS Pilsener ($48 c/u): ");
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            int botellas = cantidad * 12;
            if (cantidad > 0 && botellas <= productos[0].stockActual) {
                productos[0].stockActual -= botellas;
                float subtotal = cantidad * 48.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                *javasPilsener += cantidad;
                printf("\n[AGREGADO] +%d Java(s) Pilsener ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes botellas de Pilsener.\n");
            }
            system("pause");
        } else if (opcionVenta == 13) {
            printf("Cantidad de JAVAS Club ($49 c/u): ");
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            int botellas = cantidad * 12;
            if (cantidad > 0 && botellas <= productos[1].stockActual) {
                productos[1].stockActual -= botellas;
                float subtotal = cantidad * 49.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                *javasClub += cantidad;
                printf("\n[AGREGADO] +%d Java(s) Club ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes botellas de Club.\n");
            }
            system("pause");
        } else if (opcionVenta == 14) {
            printf("Cantidad de CAJAS de Cigarrillo ($6 c/u): ");
            if (scanf("%d", &cantidad) != 1) cantidad = 0;
            limpiarBuffer();
            int cigarrillos = cantidad * 20;
            if (cantidad > 0 && cigarrillos <= productos[8].stockActual) {
                productos[8].stockActual -= cigarrillos;
                float subtotal = cantidad * 6.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                printf("\n[AGREGADO] +%d Caja(s) de Cigarrillo ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes cigarrillos.\n");
            }
            system("pause");
        } else if (opcionVenta == 15) {
            cuentaActual = 0.0;
        } else if (opcionVenta != 0) {
            printf("\n[ERROR] Opcion no valida.\n");
            system("pause");
        }
    } while (opcionVenta != 0);
}

void verReporteYGuardar(Producto productos[], float gananciasTotales,
                        int pilsenerSueltas, int combosPilsener, int javasPilsener,
                        int clubSueltas, int combosClub, int javasClub) {
    FILE *archivo;
    int i, opcionSubmenu = 0;
    int vendidos[NUM_PRODUCTOS];
    int totalBotellasPilsener = pilsenerSueltas + (combosPilsener * 3) + (javasPilsener * 12);
    int totalBotellasClub = clubSueltas + (combosClub * 3) + (javasClub * 12);

    system("cls");
    printf("====================================================================\n");
    printf("                     REPORTE DE INVENTARIO Y CAJA                   \n");
    printf("====================================================================\n");
    printf("%-28s %-12s %-12s %-12s\n", "PRODUCTO (UNIDADES)", "INICIAL", "VENDIDO", "SOBRA");
    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < NUM_PRODUCTOS; i++) {
        vendidos[i] = productos[i].stockInicial - productos[i].stockActual;
        printf("%-28s %-12d %-12d %-12d\n",
               productos[i].nombre, productos[i].stockInicial, vendidos[i], productos[i].stockActual);
    }

    printf("--------------------------------------------------------------------\n");
    printf("TOTAL PILSENER VENDIDAS: %d botellas (Quedan: %d)\n", totalBotellasPilsener, productos[0].stockActual);
    printf("TOTAL CLUB VENDIDAS:     %d botellas (Quedan: %d)\n", totalBotellasClub, productos[1].stockActual);
    printf("TOTAL CAJA DEL DIA:      $%.2f\n", gananciasTotales);
    printf("====================================================================\n");

    float costoPilsener = (vendidos[0] / 12.0) * 26.11;
    float costoClub = (vendidos[1] / 12.0) * 27.95;
    float costoCigarrillos = (vendidos[8] / 120.0) * 20.00;
    float costoChupetes = (vendidos[7] / 24.0) * 3.00;
    float costoAgua = (vendidos[5] / 12.0) * 4.00;
    float gastoTotalReposicion = costoPilsener + costoClub + costoCigarrillos + costoChupetes + costoAgua;
    float gananciaNeta = gananciasTotales - gastoTotalReposicion;

    archivo = fopen(ARCHIVO, "a");
    if (archivo != NULL) {
        fprintf(archivo, "=== CIERRE DE CAJA ===\n");
        for (i = 0; i < NUM_PRODUCTOS; i++) {
            fprintf(archivo, "%s|%d|%d|%d\n",
                    productos[i].nombre, productos[i].stockInicial, vendidos[i], productos[i].stockActual);
        }
        fprintf(archivo, "TotalCaja:%.2f|CostoReposicion:%.2f|GananciaLibre:%.2f\n\n",
                gananciasTotales, gastoTotalReposicion, gananciaNeta);
        fclose(archivo);
        printf("[OK] Cierre guardado en %s\n", ARCHIVO);
    }

    printf("\n [1] Ver gasto de reposicion de mercaderia\n");
    printf(" [0] Cerrar y volver al menu principal\n");
    printf("Seleccione una opcion: ");
    if (scanf("%d", &opcionSubmenu) != 1) opcionSubmenu = 0;
    limpiarBuffer();

    if (opcionSubmenu == 1) {
        printf("\nTOTAL A GASTAR EN REPOSICION: $%.2f\n", gastoTotalReposicion);
        printf("GANANCIA LIBRE DEL DIA:       $%.2f\n\n", gananciaNeta);
        system("pause");
    }
}

void leerHistorial(void) {
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[200];

    system("cls");
    printf("=== HISTORIAL DE CIERRES GUARDADOS ===\n\n");
    if (archivo == NULL) {
        printf("No hay historial guardado todavia.\n");
        system("pause");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        printf("%s", linea);
    }

    fclose(archivo);
    printf("\n");
    system("pause");
}

void actualizarProducto(Producto productos[]) {
    int i, idx, nuevoStock;
    float nuevoPrecio;

    system("cls");
    printf("=== ACTUALIZAR PRODUCTO ===\n\n");
    for (i = 0; i < NUM_PRODUCTOS; i++) {
        printf("%d. %-28s | Stock: %d | Precio: $%.2f\n",
               i + 1, productos[i].nombre, productos[i].stockActual, productos[i].precioUnitario);
    }
    printf("Seleccione el numero de producto (0 para cancelar): ");
    if (scanf("%d", &idx) != 1) idx = 0;
    limpiarBuffer();

    if (idx >= 1 && idx <= NUM_PRODUCTOS) {
        idx--;
        printf("Nuevo stock actual para %s: ", productos[idx].nombre);
        if (scanf("%d", &nuevoStock) == 1 && nuevoStock >= 0) {
            productos[idx].stockActual = nuevoStock;
        }
        limpiarBuffer();

        printf("Nuevo precio unitario para %s: ", productos[idx].nombre);
        if (scanf("%f", &nuevoPrecio) == 1 && nuevoPrecio >= 0) {
            productos[idx].precioUnitario = nuevoPrecio;
        }
        limpiarBuffer();
        printf("\n[OK] Producto actualizado.\n");
    }
    system("pause");
}

void eliminarHistorial(void) {
    char conf;
    system("cls");
    printf("=== ELIMINAR HISTORIAL ===\n");
    printf("Seguro que desea borrar %s? (S/N): ", ARCHIVO);
    scanf(" %c", &conf);
    limpiarBuffer();

    if (conf == 'S' || conf == 's') {
        if (remove(ARCHIVO) == 0) {
            printf("\n[OK] Archivo eliminado correctamente.\n");
        } else {
            printf("\n[ERROR] No se pudo eliminar (no existe o esta abierto).\n");
        }
    } else {
        printf("\nOperacion cancelada.\n");
    }
    system("pause");
}
