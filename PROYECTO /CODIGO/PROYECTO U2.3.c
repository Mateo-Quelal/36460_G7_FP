#include <stdio.h>

int main() {
    int opcion = 0;

    do {
        printf("\nMENU PRINCIPAL\n");
        printf("1. Registrar catalogo e ingreso de botellas\n");
        printf("2. Configurar stock minimo critico\n");
        printf("3. Registrar salida por venta\n");
        printf("4. Registrar merma o cortesia VIP\n");
        printf("5. Ver inventario actualizado\n");
        printf("6. Resumen de cierre de jornada\n");
        printf("7. Salir\n");
        printf("Elija una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Opcion 1 seleccionada.\n");
                break;
            case 2:
                printf("Opcion 2 seleccionada.\n");
                break;
            case 3:
                printf("Opcion 3 seleccionada.\n");
                break;
            case 4:
                printf("Opcion 4 seleccionada.\n");
                break;
            case 5:
                printf("Opcion 5 seleccionada.\n");
                break;
            case 6:
                printf("Opcion 6 seleccionada.\n");
                break;
            case 7:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 7);

    return 0;
}
