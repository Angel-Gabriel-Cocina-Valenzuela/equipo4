#include <stdio.h>
#include <string.h>
#include<ctype.h>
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

    int codigo = leer_entero_validado("\nIngrese el codigo/matricula del alumno: ", 1, 999999999);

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
static int contiene_texto_sin_mayusculas(const char texto[], const char busqueda[]) {
    char t_min[105], b_min[105];
    int i = 0;
    while (texto[i] != '\0' && i < 104) {
        t_min[i] = (char)tolower((unsigned char)texto[i]);
        i++;
    }
    t_min[i] = '\0';

    i = 0;
    while (busqueda[i] != '\0' && i < 104) {
        b_min[i] = (char)tolower((unsigned char)busqueda[i]);
        i++;
    }
    b_min[i] = '\0';

    return strstr(t_min, b_min) != NULL;
}

static int buscar_alumno_por_nombre(const Alumno alumnos[], int total_alumnos) {
    char busqueda[50];
    printf("Ingrese el nombre o apellido a buscar: ");
    fgets(busqueda, sizeof(busqueda), stdin);
    busqueda[strcspn(busqueda, "\n")] = '\0';

    if (strlen(busqueda) == 0) {
        printf("Error: La busqueda no puede estar vacia.\n");
        return -1;
    }

    int indices_encontrados[MAX_ALUMNOS];
    int total_encontrados = 0;

    for (int i = 0; i < total_alumnos; i++) {
        char nombre_completo[105];
        snprintf(nombre_completo, sizeof(nombre_completo), "%s %s", alumnos[i].nombres, alumnos[i].apellidos);

        if (contiene_texto_sin_mayusculas(nombre_completo, busqueda)) {
            indices_encontrados[total_encontrados] = i;
            printf("%d) [Codigo: %d] %s %s (%s)\n",
                   total_encontrados + 1,
                   alumnos[i].codigo,
                   alumnos[i].nombres,
                   alumnos[i].apellidos,
                   alumnos[i].estado == 0 ? "Activo" : "Sancionado");
            total_encontrados++;
        }
    }

    if (total_encontrados == 0) {
        printf("No se encontraron alumnos que coincidan con \"%s\".\n", busqueda);
        return -1;
    }

    if (total_encontrados == 1) {
        return indices_encontrados[0];
    }

    int seleccion = leer_entero_validado("Seleccione el numero del alumno de la lista: ", 1, total_encontrados);
    return indices_encontrados[seleccion - 1];
}

void consultar_prestamos_alumno(const Alumno alumnos[], int total_alumnos,
    const Prestamo prestamos[], int total_prestamos,
    const Libro inventario[], int total_libros) {
    if (total_alumnos == 0) {
        printf("\nNo hay alumnos registrados en el sistema.\n");
        return;
    }

    printf("\nConsultar prestamos por:\n");
    printf("1. Codigo / Matricula\n");
    printf("2. Nombre o Apellido\n");
    int opcion = leer_entero_validado("Elija una opcion (1-2): ", 1, 2);

    int idx_alumno = -1;
    if (opcion == 1) {
        int codigo = leer_entero_validado("Ingrese el codigo del alumno: ", 1, 999999999);
        idx_alumno = buscar_indice_alumno(alumnos, total_alumnos, codigo);
        if (idx_alumno == -1) {
            printf("Error: No se encontro ningun alumno con el codigo %d.\n", codigo);
            return;
        }
    } else {
        idx_alumno = buscar_alumno_por_nombre(alumnos, total_alumnos);
        if (idx_alumno == -1) {
            return;
        }
    }

    int codigo_alumno = alumnos[idx_alumno].codigo;

    printf("\n--- Prestamos Activos de %s %s (Estado: %s) ---\n",
    alumnos[idx_alumno].nombres,
    alumnos[idx_alumno].apellidos,
    alumnos[idx_alumno].estado == 0 ? "Activo" : "Sancionado");

    int encontrados = 0;
    for (int i = 0; i < total_prestamos; i++) {
        if (prestamos[i].codigo_alumno == codigo_alumno && prestamos[i].estatus == 0) {
            const char *titulo_libro = "Libro desconocido";
            for (int j = 0; j < total_libros; j++) {
                if (inventario[j].codigo == prestamos[i].codigo_libro) {
                    titulo_libro = inventario[j].titulo;
                    break;
                }
            }

            printf("- Folio #%d | Libro: %s | Entrega limite: %02d/%02d/%04d\n",
                   prestamos[i].folio,
                   titulo_libro,
                   prestamos[i].fecha_entrega.dia,
                   prestamos[i].fecha_entrega.mes,
                   prestamos[i].fecha_entrega.anio);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Este alumno no tiene prestamos activos actualmente.\n");
    }
}