#include <stdio.h>
#include "reportes.h"
#include "libros.h"
#include "alumnos.h"
#include "utilidades.h"

void ver_alumnos_retrasados(const Prestamo prestamos[], int total_prestamos,
                            const Alumno alumnos[], int total_alumnos,
                            const Libro inventario[], int total_libros,
                            Fecha fecha_actual) {

    int prestamo_vencido,total_encontrados=0,indice_libro;

        printf("ALUMNOS CON PRESTAMO ATRASADO\n");

            for(int i=0;i<total_alumnos;i++){
                prestamo_vencido = 0;
                    for(int j=0;j<total_prestamos;j++){
                        if(prestamos[j].estatus==0 && prestamos[j].codigo_alumno==alumnos[i].codigo){
                        if(convertir_fecha_numero(prestamos[j].fecha_entrega)<convertir_fecha_numero(fecha_actual)){
                        if(prestamo_vencido==0){
                            printf("codigo: %d\n",alumnos[i].codigo);
                            printf("Alumno: %s %s\n",alumnos[i].nombres,alumnos[i].apellidos);

                            prestamo_vencido=1;
                            total_encontrados=1;
                                }
            indice_libro=buscar_indice_libro(inventario,total_libros,prestamos[j].codigo_libro);
                if(indice_libro != -1){
                    printf("Devolucion atrasada: %s\n",inventario[indice_libro].titulo);
                }
                            }
                        }
                    }

            }
            if(total_encontrados==0){
                printf("No hay alumnos con prestamos atrasados\n");
            }
}

void reporte_mas_prestados(const Libro inventario[], int total_libros, const Prestamo prestamos[], int total_prestamos){

    int mes,anio;
    int cantidad_libros_prestados=0;
    int total_prestamos_libro[MAX_LIBROS]={0};
    int indice_libros[MAX_LIBROS];


    printf("--REPORTE DE LIBROS MAS PRESTADOS--\n");

     mes=leer_entero_validado("seleccione el mes que desea consultar (1-12): ",1,12);
     anio=leer_entero_validado("ingrese el anio correspondiente: ",2000,2026);

        if(mes<1||mes>12){
            printf("El mes que ingreso no es valido\n");

            return;
        }
        for(int i=0;i<total_prestamos;i++){
            if(prestamos[i].fecha_salida.mes==mes && prestamos[i].fecha_salida.anio==anio){

               int indice_libro=buscar_indice_libro(inventario, total_libros, prestamos[i].codigo_libro);
                if(indice_libro != -1){
                    total_prestamos_libro[indice_libro]++;
                }
            }
        }
        for(int i=0;i<total_libros;i++){ //for para llenar los indices
            indice_libros[i]=i;
        }
        for(int i=0;i<total_libros;i++){ //for anidados para ordenar los libros de mayor a menor segun la cantidad de prestamos registrados
            for(int j=0;j<total_libros-i-1;j++){
                if(total_prestamos_libro[indice_libros[j]]<total_prestamos_libro[indice_libros[j+1]]){
                    int temp=indice_libros[j]; //guarda de manera temporal el indice actual
                    indice_libros[j]=indice_libros[j+1];
                    indice_libros[j+1]=temp;
                }
            }
        }
        printf("RESULTADOS DE LA BUSQUEDA\n");
            for(int i=0;i<total_libros;i++){
                if(total_prestamos_libro[indice_libros[i]]>0){
                     printf("Libro: %s | prestamos: %d\n", inventario[indice_libros[i]].titulo, total_prestamos_libro[indice_libros[i]]);

                     cantidad_libros_prestados++;
             }
        }
                if(cantidad_libros_prestados==0){ //solo para verificar si existen prestamos registrados en el periodo que seleccione el cliente
                    printf("No existen registros de prestamos en el periodo seleccionado\n");
                }

          }
