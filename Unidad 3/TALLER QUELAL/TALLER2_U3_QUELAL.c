#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PERSONAS 10

// RF01 - Estructura principal:
// Nombre: Persona
// Que guarda: nombre, edad, ciudad y rep (veces que se repite el nombre)
typedef struct {
    char nombre[100];
    int edad;
    char ciudad[100];
    int rep;
} Persona;

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void quitarSaltoLinea(char texto[]) {
    texto[strcspn(texto, "\n")] = '\0';
}

int main(void) {
    // RF02 - Como se guarda la estructura:
    // Se guarda en memoria dentro de un arreglo de estructuras llamado "personas" (hasta 10 fichas)
    Persona personas[MAX_PERSONAS];
    int n = 0;
    int i, j;
    int sumaEdades = 0;
    float media = 0.0;
    int maxRep = 0;

    // RF02 - Pedir cantidad de personas y validar que sea un numero entero entre 1 y 10
    do {
        printf("Introduzca numero de personas (1 a 10): ");
        if (scanf("%d", &n) != 1) {
            limpiarBuffer();
            printf("ERROR: Ingrese un numero entero valido.\n");
            n = 0;
            continue;
        }
        limpiarBuffer();

        if (n < 1 || n > MAX_PERSONAS) {
            printf("ERROR: El numero de personas debe estar entre 1 y 10.\n");
        }
    } while (n < 1 || n > MAX_PERSONAS);

    // RF03 y RF04 - Registrar datos de cada persona y acumular edades
    for (i = 0; i < n; i++) {
        printf("\n--- Persona %d ---\n", i + 1);

        // RF03 - Guarda el nombre en el campo "nombre" de personas[i]
        printf("Introduzca nombre: ");
        fgets(personas[i].nombre, sizeof(personas[i].nombre), stdin);
        quitarSaltoLinea(personas[i].nombre);

        // RF03 - Guarda la edad validando que no sea negativa
        do {
            printf("Introduzca edad: ");
            if (scanf("%d", &personas[i].edad) != 1 || personas[i].edad < 0) {
                limpiarBuffer();
                printf("ERROR: Ingrese una edad valida (0 o mayor).\n");
                personas[i].edad = -1;
                continue;
            }
            limpiarBuffer();
        } while (personas[i].edad < 0);

        // RF03 - Guarda la ciudad en el campo "ciudad" de personas[i]
        printf("Introduzca ciudad de residencia: ");
        fgets(personas[i].ciudad, sizeof(personas[i].ciudad), stdin);
        quitarSaltoLinea(personas[i].ciudad);

        // RF04 - Acumula edades para calcular el promedio
        sumaEdades += personas[i].edad;
        personas[i].rep = 0;
    }

    // RF04 - Calcular edad media (conversion a float para conservar decimales)
    media = (float)sumaEdades / n;

    // RF05 - Contar cuantas veces se repite cada nombre usando strcmp
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (strcmp(personas[i].nombre, personas[j].nombre) == 0) {
                personas[i].rep++;
            }
        }
    }

    // RF06 - Encontrar el numero mas alto de repeticiones guardado en "rep"
    maxRep = personas[0].rep;
    for (i = 1; i < n; i++) {
        if (personas[i].rep > maxRep) {
            maxRep = personas[i].rep;
        }
    }

    // RF07 - Mostrar edad media con 2 decimales y nombres mas frecuentes sin duplicados
    printf("\n==========================================\n");
    printf("La edad media es %.2f\n", media);
    printf("El/Los nombres mas frecuentes son:\n");

    for (i = 0; i < n; i++) {
        if (personas[i].rep == maxRep) {
            int yaMostrado = 0;
            for (j = 0; j < i; j++) {
                if (strcmp(personas[i].nombre, personas[j].nombre) == 0) {
                    yaMostrado = 1;
                    break;
                }
            }
            if (!yaMostrado) {
                printf(" - %s (%d veces)\n", personas[i].nombre, personas[i].rep);
            }
        }
    }
    printf("==========================================\n");

    return 0;
}
