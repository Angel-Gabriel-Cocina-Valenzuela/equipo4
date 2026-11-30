#include <stdio.h>
#include "utilidades.h"

int leer_entero_validado(const char mensaje[], int min, int max) {
    int valor;
    int leido;
    int c;

    while (1) {
        printf("%s", mensaje);
        leido = scanf("%d", &valor);

        // Limpiar el resto de la linea (incluyendo el '\n' para no romper fgets)
        while ((c = getchar()) != '\n' && c != EOF);

        if (leido == 1 && valor >= min && valor <= max) {
            return valor;
        }

        printf("Error: Ingrese un numero entero valido entre %d y %d.\n", min, max);
    }
}

Fecha leer_fecha_validada(const char mensaje[]) {
    Fecha f = {1, 1, 2026};// es provicional por que me daba error si no le ponia el dato
    return f;
}

Fecha calcular_fecha_entrega(Fecha salida, int dias_sumar) {
    return salida;
}

long convertir_fecha_numero(Fecha f) {
    return (long)f.anio * 10000 + f.mes * 100 + f.dia;
}