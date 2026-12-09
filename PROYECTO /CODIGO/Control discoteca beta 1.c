#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "INVENTARIO_VENTAS"
#define ARCHIVO "INVENTARIO_VENTAS/CIERRE_CAJA.txt"
#define NUM_PRODUCTOS 9

// Estructura unificada: almacena el stock en UNIDADES reales (botellas, cigarrillos, chupetes, etc.)
typedef struct {
    char nombre[30];
    int stockInicial;
    int stockActual;
    float precioUnitario;
} Producto;

// Declaracion de funciones
void crearCarpeta(void);
void limpiarBuffer(void);
void cargarInventario(Producto productos[]);
void registrarVentas(Producto productos[], float *gananciasTotales,
                     int *pilsenerSueltas, int *combosPilsener, int *javasPilsener,
                     int *clubSueltas, int *combosClub, int *javasClub);
void verReporteYGuardar(Producto productos[], float gananciasTotales,
                        int pilsenerSueltas, int combosPilsener, int javasPilsener,
                        int clubSueltas, int combosClub, int javasClub);

int main() {
    // 9 inventarios base unificados (las ventas por java, combo o caja descuentan de aqui)
    Producto productos[NUM_PRODUCTOS] = {
        {"Cerveza Pilsener 1lt",    0, 0, 3.50},  // Indice 0 (en botellas)
        {"Cerveza Club 850ml",      0, 0, 4.00},  // Indice 1 (en botellas)
        {"Cerveza Corona Six Pack", 0, 0, 12.00}, // Indice 2 (en six packs)
        {"Pilsener Lata Six Pack",  0, 0, 12.00}, // Indice 3 (en six packs)
        {"Whisky Old Times",        0, 0, 25.00}, // Indice 4 (en botellas)
        {"Agua",                    0, 0, 1.00},  // Indice 5 (en botellas)
        {"Funda Chicles",           0, 0, 0.50},  // Indice 6 (en fundas)
        {"Chupetes",                0, 0, 0.50},  // Indice 7 (en unidades)
        {"Cigarrillo Marlboro",     0, 0, 0.50}   // Indice 8 (en cigarrillos)
    };

    float gananciasTotales = 0.0;

    // Contadores detallados para desglose de cervezas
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
        printf("3. Ver Cierre de Caja, Desglose y Costo de Reposicion\n");
        printf("4. Salir\n");
        printf("-----------------------------------------------------------------\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcionMenu);
        limpiarBuffer();

        switch (opcionMenu) {
            case 1:
                cargarInventario(productos);
                // Reiniciamos todos los acumuladores del dia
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
                system("cls");
                printf("Cerrando sistema. Buen trabajo!\n");
                break;

            default:
                printf("\n[ERROR] Opcion incorrecta. Intente de nuevo.\n\n");
                system("pause");
        }

    } while (opcionMenu != 4);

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

// Opcion 1: Pide por bultos (javas, packs, fundas, cajas) y convierte a unidades reales
void cargarInventario(Producto productos[]) {
    int i, cantidad, totalUnidades;

    system("cls");
    printf("=================================================================\n");
    printf("               INGRESO DE INVENTARIO INICIAL DEL DIA             \n");
    printf("=================================================================\n\n");

    for (i = 0; i < NUM_PRODUCTOS; i++) {
        if (i == 0) {
            printf("Cantidad de JAVAS de Pilsener 1lt (12 bot. c/u): ");
        } else if (i == 1) {
            printf("Cantidad de JAVAS de Club 850ml (12 bot. c/u):   ");
        } else if (i == 5) {
            printf("Cantidad de PACKS de Agua (12 bot. c/u):         ");
        } else if (i == 7) {
            printf("Cantidad de FUNDAS de Chupetes (24 u. c/u):      ");
        } else if (i == 8) {
            printf("Cantidad de CAJAS de Cigarrillos (20 u. c/u):    ");
        } else {
            printf("Cantidad inicial de %-29s: ", productos[i].nombre);
        }

        scanf("%d", &cantidad);
        limpiarBuffer();

        if (cantidad < 0) {
            cantidad = 0;
        }

        // Conversion automatica a unidades totales disponibles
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

// Opcion 2: Caja continua mostrando solo el subtotal del cliente actual
void registrarVentas(Producto productos[], float *gananciasTotales,
                     int *pilsenerSueltas, int *combosPilsener, int *javasPilsener,
                     int *clubSueltas, int *combosClub, int *javasClub) {
    int opcionVenta = -1;
    int cantidad = 0;
    float cuentaActual = 0.0;
    int i;

    do {
        system("cls");
        printf("=================================================================\n");
        printf("                CAJA - REGISTRO CONTINUO DE VENTAS               \n");
        printf("=================================================================\n");

        // Opciones 1 a 9: Ventas por unidad/pack base
        for (i = 0; i < NUM_PRODUCTOS; i++) {
            printf(" %2d. %-28s ($%5.2f) | Disp: %d\n",
                   i + 1, productos[i].nombre, productos[i].precioUnitario, productos[i].stockActual);
        }

        // Opciones 10 a 14: Combos, Javas completas y Caja de cigarrillos
        printf(" 10. COMBO Pilsener 1lt           (3 x $11.00)\n");
        printf(" 11. COMBO Club 850ml             (3 x $12.00)\n");
        printf(" 12. JAVA Pilsener Completa       (12 x $48.00)\n");
        printf(" 13. JAVA Club Completa           (12 x $49.00)\n");
        printf(" 14. CAJA Cigarrillo Marlboro     (20 x $ 6.00)\n");

        // Separador exclusivo para opciones administrativas de caja
        printf("-----------------------------------------------------------------\n");
        printf("                   --- OPCIONES DE CONTROL ---                   \n");
        printf(" 15. Nuevo Cliente (Reiniciar cuenta de pantalla)\n");
        printf("  0. Terminar y volver al menu principal\n");
        printf("=================================================================\n");
        printf(" SUBTOTAL CLIENTE ACTUAL: $%.2f\n", cuentaActual);
        printf("=================================================================\n");
        printf("Ingrese opcion: ");
        scanf("%d", &opcionVenta);
        limpiarBuffer();

        if (opcionVenta >= 1 && opcionVenta <= NUM_PRODUCTOS) {
            int idx = opcionVenta - 1;
            printf("Cantidad de %s: ", productos[idx].nombre);
            scanf("%d", &cantidad);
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
        }
        else if (opcionVenta == 10) {
            printf("Cantidad de COMBOS Pilsener (3x$11): ");
            scanf("%d", &cantidad);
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
                printf("\n[ERROR] No hay suficientes botellas de Pilsener (quedan %d).\n", productos[0].stockActual);
            }
            system("pause");
        }
        else if (opcionVenta == 11) {
            printf("Cantidad de COMBOS Club (3x$12): ");
            scanf("%d", &cantidad);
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
                printf("\n[ERROR] No hay suficientes botellas de Club (quedan %d).\n", productos[1].stockActual);
            }
            system("pause");
        }
        else if (opcionVenta == 12) {
            printf("Cantidad de JAVAS Pilsener ($48 c/u): ");
            scanf("%d", &cantidad);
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
                printf("\n[ERROR] No hay suficientes botellas de Pilsener (quedan %d).\n", productos[0].stockActual);
            }
            system("pause");
        }
        else if (opcionVenta == 13) {
            printf("Cantidad de JAVAS Club ($49 c/u): ");
            scanf("%d", &cantidad);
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
                printf("\n[ERROR] No hay suficientes botellas de Club (quedan %d).\n", productos[1].stockActual);
            }
            system("pause");
        }
        else if (opcionVenta == 14) {
            printf("Cantidad de CAJAS de Cigarrillo ($6 c/u): ");
            scanf("%d", &cantidad);
            limpiarBuffer();
            int cigarrillos = cantidad * 20;

            if (cantidad > 0 && cigarrillos <= productos[8].stockActual) {
                productos[8].stockActual -= cigarrillos;
                float subtotal = cantidad * 6.00;
                cuentaActual += subtotal;
                *gananciasTotales += subtotal;
                printf("\n[AGREGADO] +%d Caja(s) de Cigarrillo ($%.2f)\n", cantidad, subtotal);
            } else {
                printf("\n[ERROR] No hay suficientes cigarrillos (quedan %d unidades).\n", productos[8].stockActual);
            }
            system("pause");
        }
        else if (opcionVenta == 15) {
            cuentaActual = 0.0;
        }
        else if (opcionVenta != 0) {
            printf("\n[ERROR] Opcion no valida.\n");
            system("pause");
        }

    } while (opcionVenta != 0);
}

// Opcion 3: Muestra cierre de caja, desglose de botellas y pregunta si desea ver reposicion
void verReporteYGuardar(Producto productos[], float gananciasTotales,
                        int pilsenerSueltas, int combosPilsener, int javasPilsener,
                        int clubSueltas, int combosClub, int javasClub) {
    FILE *archivo;
    int i, opcionSubmenu = 0;
    int vendidos[NUM_PRODUCTOS];

    // Calculos totales de botellas vendidas por modalidad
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
    printf("                  DESGLOSE DE VENTAS DE CERVEZA                     \n");
    printf("--------------------------------------------------------------------\n");
    printf("PILSENER 1lt -> Individual: %d | Combos: %d (%d bot.) | Javas: %d (%d bot.)\n",
           pilsenerSueltas, combosPilsener, combosPilsener * 3, javasPilsener, javasPilsener * 12);
    printf("   => TOTAL PILSENER VENDIDAS: %d botellas (Quedan: %d botellas)\n\n",
           totalBotellasPilsener, productos[0].stockActual);

    printf("CLUB 850ml   -> Individual: %d | Combos: %d (%d bot.) | Javas: %d (%d bot.)\n",
           clubSueltas, combosClub, combosClub * 3, javasClub, javasClub * 12);
    printf("   => TOTAL CLUB VENDIDAS:     %d botellas (Quedan: %d botellas)\n",
           totalBotellasClub, productos[1].stockActual);
    printf("--------------------------------------------------------------------\n");
    printf("TOTAL CAJA DEL DIA (INGRESO BRUTO): $%.2f\n", gananciasTotales);
    printf("====================================================================\n");

    // Calculo previo de reposicion para guardarlo tambien en el archivo de respaldo
    float costoPilsener = (vendidos[0] / 12.0) * 26.11;
    float costoClub = (vendidos[1] / 12.0) * 27.95;
    float costoCigarrillos = (vendidos[8] / 120.0) * 20.00; // 6 cajas * 20 = 120 cigarrillos por $20
    float costoChupetes = (vendidos[7] / 24.0) * 3.00;
    float costoAgua = (vendidos[5] / 12.0) * 4.00;

    float gastoTotalReposicion = costoPilsener + costoClub + costoCigarrillos + costoChupetes + costoAgua;
    float gananciaNeta = gananciasTotales - gastoTotalReposicion;

    // Guardar en archivo sin borrar cierres pasados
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

    // Submenu interactivo solicitado para ver reposicion o cerrar
    printf("\n--------------------------------------------------------------------\n");
    printf(" [1] Ver gasto de reposicion de mercaderia\n");
    printf(" [0] Cerrar y volver al menu principal\n");
    printf("--------------------------------------------------------------------\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opcionSubmenu);
    limpiarBuffer();

    if (opcionSubmenu == 1) {
        printf("\n====================================================================\n");
        printf("                  CALCULO DE REPOSICION DE STOCK                    \n");
        printf("====================================================================\n");
        printf(" - Pilsener (%d bot. / 12 a $26.11):         $%.2f\n", vendidos[0], costoPilsener);
        printf(" - Club (%d bot. / 12 a $27.95):             $%.2f\n", vendidos[1], costoClub);
        printf(" - Cigarrillos (%d u. / 120 u. a $20.00):    $%.2f\n", vendidos[8], costoCigarrillos);
        printf(" - Chupetes (%d u. / 24 u. a $3.00):         $%.2f\n", vendidos[7], costoChupetes);
        printf(" - Agua (%d bot. / 12 bot. a $4.00):         $%.2f\n", vendidos[5], costoAgua);
        printf("--------------------------------------------------------------------\n");
        printf(" TOTAL A GASTAR EN REPOSICION:               $%.2f\n", gastoTotalReposicion);
        printf(" GANANCIA LIBRE DEL DIA:                     $%.2f\n", gananciaNeta);
        printf("====================================================================\n\n");
        system("pause");
    }
}
