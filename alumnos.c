#include <stdio.h>
#include <string.h>
#include "alumnos.h"
#include "utilidades.h"

int buscar_indice_alumno(const Alumno alumnos[], int total_alumnos, int codigo_alumno) {
    for (int i = 0; i < total_alumnos; i++) {
        if (alumnos[i].codigo == codigo_alumno) {
            return i;
        }
    }
    return -1;
}

void registrar_alumno(Alumno alumnos[], int *total_alumnos) {
    if (*total_alumnos >= MAX_ALUMNOS) {
        printf("\nError: Se ha alcanzado el limite maximo de alumnos (%d).\n", MAX_ALUMNOS);
        return;
    }

    int codigo = leer_entero_validado("\nIngrese el codigo/matricula del alumno: ", 1, 99999999);

    if (buscar_indice_alumno(alumnos, *total_alumnos, codigo) != -1) {
        printf("Error: Ya existe un alumno registrado con el codigo %d.\n", codigo);
        return;
    }

    Alumno nuevo;
    nuevo.codigo = codigo;

    printf("Ingrese los nombres del alumno: ");
    fgets(nuevo.nombres, sizeof(nuevo.nombres), stdin);
    nuevo.nombres[strcspn(nuevo.nombres, "\n")] = '\0';

    printf("Ingrese los apellidos del alumno: ");
    fgets(nuevo.apellidos, sizeof(nuevo.apellidos), stdin);
    nuevo.apellidos[strcspn(nuevo.apellidos, "\n")] = '\0';

    nuevo.estado = 0; // 0 = activo

    alumnos[*total_alumnos] = nuevo;
    (*total_alumnos)++;

    printf("Alumno registrado exitosamente.\n");
}

void consultar_prestamos_alumno(const Alumno alumnos[], int total_alumnos,
    const Prestamo prestamos[], int total_prestamos,
    const Libro inventario[], int total_libros) {
    printf("Pendiente: Consultar prestamos de alumno");
}