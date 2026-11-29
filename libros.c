#include <stdio.h>
#include <string.h>
#include "libros.h"
#include "utilidades.h"

// Funcion sencilla para leer frases con espacios sin usar scanf
static void leer_cadena(const char mensaje[], char destino[], int tam) {
    printf("%s", mensaje);
    fgets(destino, tam, stdin);
    destino[strcspn(destino, "\r\n")] = '\0'; // Quita el Enter del final
}

// Busca un libro por codigo y regresa su posicion en el arreglo (-1 si no existe)
int buscar_indice_libro(const Libro inventario[], int total_libros, int codigo_libro) {
    int i;
    for (i = 0; i < total_libros; i++) {
        if (inventario[i].codigo == codigo_libro) {
            return i;
        }
    }
    return -1;
}

void registrar_libro(Libro inventario[], int *total_libros) {
    Libro nuevo;
    int codigo_repetido = 1;

    printf("\n--- REGISTRAR LIBRO ---\n");

    // Vemos que haya espacio en el arreglo
    if (*total_libros >= MAX_LIBROS) {
        printf("Error: Inventario lleno (maximo %d libros).\n", MAX_LIBROS);
        return;
    }

    // Pedimos codigo y verificamos que no exista ya
    while (codigo_repetido) {
        nuevo.codigo = leer_entero_validado("Codigo del libro (1 - 99999): ", 1, 99999);
        if (buscar_indice_libro(inventario, *total_libros, nuevo.codigo) != -1) {
            printf("Error: Ya existe un libro con el codigo %d.\n", nuevo.codigo);
        } else {
            codigo_repetido = 0;
        }
    }

    // Leemos datos de texto (solo el subtitulo permite quedar vacio)
    leer_cadena("Titulo: ", nuevo.titulo, sizeof(nuevo.titulo));
    leer_cadena("Subtitulo (Enter para omitir): ", nuevo.subtitulo, sizeof(nuevo.subtitulo));
    leer_cadena("Autor: ", nuevo.autor, sizeof(nuevo.autor));

    // Pedir ejemplares e inicializar valores por defecto
    nuevo.ejemplares_totales = leer_entero_validado("Cantidad de ejemplares: ", 1, 500);
    nuevo.ejemplares_disponibles = nuevo.ejemplares_totales;
    nuevo.veces_prestado = 0;

    // Guardar en el inventario y aumentar el contador por puntero
    inventario[*total_libros] = nuevo;
    (*total_libros)++;

    printf("Libro registrado con exito. Total actual: %d\n", *total_libros);
}

void buscar_libro_titulo(const Libro inventario[], int total_libros) {
    char busqueda[60];
    int i;
    int encontrados = 0;

    printf("\n--- BUSCAR LIBRO POR TITULO ---\n");

    // Verificamos que haya libros registrados antes de buscar
    if (total_libros == 0) {
        printf("No hay libros registrados en el inventario.\n");
        return;
    }

    // Leemos la palabra o frase a buscar
    leer_cadena("Ingrese palabra o titulo a buscar: ", busqueda, sizeof(busqueda));

    // Recorremos el inventario buscando coincidencias parciales en titulo o subtitulo
    for (i = 0; i < total_libros; i++) {
        if (strstr(inventario[i].titulo, busqueda) != NULL ||
            strstr(inventario[i].subtitulo, busqueda) != NULL) {

            printf("\nCodigo: %d | Titulo: %s", inventario[i].codigo, inventario[i].titulo);
            if (strlen(inventario[i].subtitulo) > 0) {
                printf(" (%s)", inventario[i].subtitulo);
            }
            printf("\nAutor: %s | Disponibles: %d de %d\n",
                   inventario[i].autor,
                   inventario[i].ejemplares_disponibles,
                   inventario[i].ejemplares_totales);
            encontrados++;
        }
    }

    // Si no hubo ninguna coincidencia, avisamos al usuario
    if (encontrados == 0) {
        printf("No se encontraron libros con ese texto.\n");
    }
}