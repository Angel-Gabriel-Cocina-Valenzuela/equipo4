
#include <stdio.h>
#include "prestamos.h"
#include "libros.h"
#include "alumnos.h"
#include "utilidades.h"

/*Funcion auxiliar para leer numeros enteros.*/

static int leer_entero(const char *mensaje, int *numero)
{
    int c;

    printf("%s", mensaje);

    int resultado = scanf("%d", numero);

    // Limpiar la entrada
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }

    return resultado == 1;
}

/*Funcion auxiliar para validar fechas.
  Comprueba los rangos basicos de dia, mes y anio.*/

  static int fecha_valida(Fecha fecha)
{
    if (fecha.dia < 1 || fecha.dia > 31 ||
        fecha.mes < 1 || fecha.mes > 12 ||
        fecha.anio < 1)
    {
        return 0;
    }

    return 1;
}

/*
    Funcion: contar_activos_recursivo

    Cuenta los prestamos activos de un alumno
    utilizando recursividad.
*/

int contar_activos_recursivo(
    const Prestamo prestamos[],
    int total_prestamos,
    int codigo_alumno,
    int indice)
{
    // Caso base
    if (indice >= total_prestamos)
    {
        return 0;
    }

    // Comprobar si el prestamo pertenece al alumno
    // y sigue activo
    if (prestamos[indice].codigo_alumno == codigo_alumno &&
        prestamos[indice].estatus == 0)
    {
        return 1 + contar_activos_recursivo(
            prestamos,
            total_prestamos,
            codigo_alumno,
            indice + 1);
    }

    // Continuar revisando los prestamos
    return contar_activos_recursivo(
        prestamos,
        total_prestamos,
        codigo_alumno,
        indice + 1);
}

/*
    Funcion: registrar_prestamo

    Registra el prestamo de un libro.
    Verifica al alumno, la disponibilidad
    del libro y el limite de prestamos.

    La bibliotecaria ingresa las fechas.
*/
void registrar_prestamo(
    Prestamo prestamos[], int *total_prestamos,
    Libro inventario[], int total_libros,
    const Alumno alumnos[], int total_alumnos)
{
    if (*total_prestamos >= MAX_PRESTAMOS)
    {
        printf("El registro de prestamos esta lleno.\n");
        return;
    }

    int codigo_alumno;
    int codigo_libro;
    int indice_alumno = -1;

    // Solicitar el codigo del alumno
    if (!leer_entero("Codigo del alumno: ", &codigo_alumno))
    {
        printf("Codigo de alumno invalido.\n");
        return;
    }

    // Buscar al alumno
    for (int i = 0; i < total_alumnos; i++)
    {
        if (alumnos[i].codigo == codigo_alumno)
        {
            indice_alumno = i;
            break;
        }
    }

    if (indice_alumno == -1)
    {
        printf("El alumno no existe.\n");
        return;
    }

    // Comprobar que el alumno no este sancionado
    if (alumnos[indice_alumno].estado != 0)
    {
        printf("El alumno esta sancionado.\n");
        return;
    }

    // Contar los prestamos activos del alumno
    int activos = contar_activos_recursivo(
        prestamos, *total_prestamos, codigo_alumno, 0);

    if (activos >= MAX_LIBROS_ALUMNO)
    {
        printf("El alumno alcanzo el limite de prestamos.\n");
        return;
    }

    // Solicitar el codigo del libro
    if (!leer_entero("Codigo del libro: ", &codigo_libro))
    {
        printf("Codigo de libro invalido.\n");
        return;
    }

    // Buscar el libro
    int indice_libro = buscar_indice_libro(
        inventario, total_libros, codigo_libro);

    if (indice_libro == -1)
    {
        printf("El libro no existe.\n");
        return;
    }

    // Verificar la disponibilidad
    if (inventario[indice_libro].ejemplares_disponibles <= 0)
    {
        printf("No hay ejemplares disponibles.\n");
        return;
    }

    // Solicitar las fechas manualmente
    Fecha salida;
    Fecha entrega;

    printf("\nFecha del prestamo\n");

    if (!leer_entero("Dia: ", &salida.dia) ||
        !leer_entero("Mes: ", &salida.mes) ||
        !leer_entero("Anio: ", &salida.anio))
    {
        printf("Fecha invalida.\n");
        return;
    }

    printf("\nFecha limite de devolucion\n");

    if (!leer_entero("Dia: ", &entrega.dia) ||
        !leer_entero("Mes: ", &entrega.mes) ||
        !leer_entero("Anio: ", &entrega.anio))
    {
        printf("Fecha invalida.\n");
        return;
    }

    // Validar los rangos basicos de las fechas
    if (!fecha_valida(salida) || !fecha_valida(entrega))
    {
        printf("Error: Fecha fuera de rango.\n");
        return;
    }

    // Comprobar que la entrega no sea anterior a la salida
    if (entrega.anio < salida.anio ||
        (entrega.anio == salida.anio &&
         entrega.mes < salida.mes) ||
        (entrega.anio == salida.anio &&
         entrega.mes == salida.mes &&
         entrega.dia < salida.dia))
    {
        printf("Error: La entrega no puede ser anterior al prestamo.\n");
        return;
    }

    // Crear el nuevo prestamo
    Prestamo nuevo = {0};

    nuevo.folio = *total_prestamos + 1;
    nuevo.codigo_alumno = codigo_alumno;
    nuevo.codigo_libro = codigo_libro;

    // Guardar las fechas
    nuevo.fecha_salida = salida;
    nuevo.fecha_entrega = entrega;

    // Estatus 0 significa prestamo activo
    nuevo.estatus = 0;

    // Guardar el prestamo en el arreglo
    prestamos[*total_prestamos] = nuevo;

    (*total_prestamos)++;

    // Actualizar los ejemplares del libro
    inventario[indice_libro].ejemplares_disponibles--;

    // Aumentar las veces que se presto el libro
    inventario[indice_libro].veces_prestado++;

    printf("\nPrestamo registrado correctamente.\n");
    printf("Folio: %d\n", nuevo.folio);

    printf("Fecha limite: %02d/%02d/%04d\n",
           nuevo.fecha_entrega.dia,
           nuevo.fecha_entrega.mes,
           nuevo.fecha_entrega.anio);
}

/*
    Funcion: registrar_devolucion

    Busca un prestamo por su folio.
    Comprueba que siga activo y lo marca
    como devuelto.

    Despues actualiza los ejemplares disponibles.
*/
void registrar_devolucion(
    Prestamo prestamos[], int total_prestamos,
    Libro inventario[], int total_libros,
    Alumno alumnos[], int total_alumnos)
{
    (void)alumnos;
    (void)total_alumnos;

    if (total_prestamos == 0)
    {
        printf("No hay prestamos registrados.\n");
        return;
    }

    int folio;
    int indice_prestamo = -1;

    // Solicitar el folio
    if (!leer_entero("Ingrese el folio: ", &folio))
    {
        printf("Folio invalido.\n");
        return;
    }

    // Buscar el prestamo
    for (int i = 0; i < total_prestamos; i++)
    {
        if (prestamos[i].folio == folio)
        {
            indice_prestamo = i;
            break;
        }
    }

    if (indice_prestamo == -1)
    {
        printf("El prestamo no existe.\n");
        return;
    }

    // Comprobar si ya fue devuelto
    if (prestamos[indice_prestamo].estatus != 0)
    {
        printf("Este prestamo ya fue devuelto.\n");
        return;
    }

    // Obtener el codigo del libro
    int codigo_libro =
        prestamos[indice_prestamo].codigo_libro;

    // Buscar el libro en el inventario
    int indice_libro = buscar_indice_libro(
        inventario, total_libros, codigo_libro);

    if (indice_libro == -1)
    {
        printf("No se encontro el libro.\n");
        return;
    }

    // Verificar que la disponibilidad sea consistente
    if (inventario[indice_libro].ejemplares_disponibles >=
        inventario[indice_libro].ejemplares_totales)
    {
        printf("Error en la cantidad de ejemplares.\n");
        return;
    }

    // Marcar el prestamo como devuelto
    prestamos[indice_prestamo].estatus = 1;

    // Aumentar los ejemplares disponibles
    inventario[indice_libro].ejemplares_disponibles++;

    printf("Devolucion registrada correctamente.\n");
}
