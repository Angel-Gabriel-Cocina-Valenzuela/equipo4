
#include <stdio.h>
#include "libros.h"

int main()
{
    Libro inventario[MAX_LIBROS] = {0};
    int total_libros = 0;

    // Registrar un libro
    registrar_libro(inventario, &total_libros);

    printf("\nLibros registrados: %d\n", total_libros);

    if (total_libros > 0)
    {
        // Limpiar la entrada pendiente del scanf
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }

        // Buscar por subtitulo
        buscar_libro_titulo(inventario, total_libros);
    }

    return 0;
}