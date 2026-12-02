#include <stdio.h>
#include <stdlib.h>

int main() {
    char nombres[6][25] = {
        "Club Botella Grande",
        "Club Lata",
        "Pilsener Botella Grande",
        "Pilsener Lata",
        "Corona Botella",
        "Corona Lata"
    };

    int stockInicial[6] = {0, 0, 0, 0, 0, 0};
    int stockActual[6]  = {0, 0, 0, 0, 0, 0};
    float precios[6]    = {3.50, 2.00, 3.00, 1.75, 3.50, 2.25};

    float gananciasTotales = 0.0;
    int combosClubVendidos = 0;
    int combosPilsenerVendidos = 0;
    int opcionMenu = 0;
    int i;

    do {
        system("cls");

        printf("=============================================================\n");
        printf("                SISTEMA DE INVENTARIO Y VENTAS               \n");
        printf("=============================================================\n");
        printf("1. Inventario Inicial (Ingresa con cuanto stock empieza el dia)\n");
        printf("2. Registrar Ventas (Modo Caja Continua)\n");
        printf("3. Ver Cierre de Caja y Reporte Total\n");
        printf("4. Salir\n");
        printf("-------------------------------------------------------------\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcionMenu);

        switch (opcionMenu) {
            case 1: {
                system("cls");
                printf("--- INGRESO DE INVENTARIO INICIAL DEL DIA ---\n\n");

                for (i = 0; i < 6; i++) {
                    int cantidad;
                    printf("Cantidad inicial de %s: ", nombres[i]);
                    scanf("%d", &cantidad);
                    if (cantidad < 0) {
                        cantidad = 0;
                    }
                    stockInicial[i] = cantidad;
                    stockActual[i] = cantidad;
                }

                gananciasTotales = 0.0;
                combosClubVendidos = 0;
                combosPilsenerVendidos = 0;

                printf("\n[OK] Inventario inicial cargado correctamente.\n\n");
                system("pause");
                break;
            }

            case 2: {
                int opcionVenta = -1;
                int cantidad = 0;
                float cuentaActual = 0.0; // Acumula lo que pide el cliente en ese momento

                // Bucle continuo hasta que presionen 0 para salir
                do {
                    system("cls");
                    printf("=============================================================\n");
                    printf("              CAJA - REGISTRO CONTINUO DE VENTAS             \n");
                    printf("=============================================================\n");

                    for (i = 0; i < 6; i++) {
                        printf(" %d. %-24s ($%.2f)  | Disponibles: %d\n",
                               i + 1, nombres[i], precios[i], stockActual[i]);
                    }
                    printf("-------------------------------------------------------------\n");
                    printf(" 7. COMBO Club Botella       (3 x $10.00)\n");
                    printf(" 8. COMBO Pilsener Botella   (3 x $8.00)\n");
                    printf(" 9. Nuevo Cliente (Reiniciar subtotal de pantalla)\n");
                    printf(" 0. Terminar y volver al menu principal\n");
                    printf("=============================================================\n");
                    printf(" SUBTOTAL CLIENTE ACTUAL: $%.2f  |  CAJA DEL DIA: $%.2f\n",
                           cuentaActual, gananciasTotales);
                    printf("=============================================================\n");
                    printf("Ingrese opcion: ");
                    scanf("%d", &opcionVenta);

                    if (opcionVenta >= 1 && opcionVenta <= 6) {
                        int idx = opcionVenta - 1;
                        printf("Cantidad de %s: ", nombres[idx]);
                        scanf("%d", &cantidad);

                        if (cantidad > 0 && cantidad <= stockActual[idx]) {
                            stockActual[idx] -= cantidad;
                            float subtotal = cantidad * precios[idx];
                            cuentaActual += subtotal;
                            gananciasTotales += subtotal;
                            printf("\n[AGREGADO] +%d %s ($%.2f)\n", cantidad, nombres[idx], subtotal);
                        } else {
                            printf("\n[ERROR] Stock insuficiente o cantidad invalida.\n");
                        }
                        system("pause");
                    }
                    else if (opcionVenta == 7) {
                        printf("Cantidad de COMBOS Club (3x$10): ");
                        scanf("%d", &cantidad);
                        int botellasNecesarias = cantidad * 3;

                        if (cantidad > 0 && botellasNecesarias <= stockActual[0]) {
                            stockActual[0] -= botellasNecesarias;
                            float subtotal = cantidad * 10.00;
                            cuentaActual += subtotal;
                            gananciasTotales += subtotal;
                            combosClubVendidos += cantidad;
                            printf("\n[AGREGADO] +%d Combo(s) Club ($%.2f)\n", cantidad, subtotal);
                        } else {
                            printf("\n[ERROR] No hay suficientes botellas de Club (quedan %d).\n", stockActual[0]);
                        }
                        system("pause");
                    }
                    else if (opcionVenta == 8) {
                        printf("Cantidad de COMBOS Pilsener (3x$8): ");
                        scanf("%d", &cantidad);
                        int botellasNecesarias = cantidad * 3;

                        if (cantidad > 0 && botellasNecesarias <= stockActual[2]) {
                            stockActual[2] -= botellasNecesarias;
                            float subtotal = cantidad * 8.00;
                            cuentaActual += subtotal;
                            gananciasTotales += subtotal;
                            combosPilsenerVendidos += cantidad;
                            printf("\n[AGREGADO] +%d Combo(s) Pilsener ($%.2f)\n", cantidad, subtotal);
                        } else {
                            printf("\n[ERROR] No hay suficientes botellas de Pilsener (quedan %d).\n", stockActual[2]);
                        }
                        system("pause");
                    }
                    else if (opcionVenta == 9) {
                        // Pone en $0.00 el subtotal visual para atender al siguiente cliente sin borrar la caja del dia
                        cuentaActual = 0.0;
                    }
                    else if (opcionVenta != 0) {
                        printf("\n[ERROR] Opcion no valida.\n");
                        system("pause");
                    }

                } while (opcionVenta != 0);
                break;
            }

            case 3: {
                system("cls");
                printf("====================================================================\n");
                printf("                     REPORTE DE INVENTARIO Y CAJA                   \n");
                printf("====================================================================\n");
                printf("%-26s %-12s %-12s %-12s\n", "PRODUCTO", "INICIAL", "VENDIDO", "SOBRA");
                printf("--------------------------------------------------------------------\n");

                for (i = 0; i < 6; i++) {
                    int vendidos = stockInicial[i] - stockActual[i];
                    printf("%-26s %-12d %-12d %-12d\n", nombres[i], stockInicial[i], vendidos, stockActual[i]);
                }

                printf("--------------------------------------------------------------------\n");
                printf("Combos Club (3x$10) vendidos:     %d\n", combosClubVendidos);
                printf("Combos Pilsener (3x$8) vendidos:  %d\n", combosPilsenerVendidos);
                printf("--------------------------------------------------------------------\n");
                printf("GANANCIA TOTAL GENERADA:          $%.2f\n", gananciasTotales);
                printf("====================================================================\n\n");
                system("pause");
                break;
            }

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
