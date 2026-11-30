#include <stdio.h>
#include "funciones.h"

int main() {
    Libro libros[10];
    int contL = 0, opc, opc2, n, siguienteID = 1;
    do {
        printf("\nSeleccione una opcion:\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libro(s)\n");
        printf("3. Buscar libro\n");
        printf("4. Prestar/Devolver libro\n");
        printf("5. Eliminar libro\n>> ");
        opc = validarEnteroRango(1,5);
        switch (opc) {
            case 1:
                if (contL == 10) {
                    printf("Biblioteca llena.\n");
                } else {
                    printf("Cuantos libros desea ingresar (maximo %d): ",10-contL);
                    n = validarEnteroRango(1,10-contL);
                    registrarLibro(libros,&contL,n,&siguienteID);
                }
                break;
            case 2:
                mostrarLibros(libros,0,contL);
                break;
            case 3:
                buscarLibro(libros,contL);
                break;
            case 4:
                actualizarEstado(libros,contL);
                break;
            case 5:
                eliminarLibro(libros,&contL);
                break;
        }
        printf("\nDesea seleccionar otra opcion 1.Si/2.No: ");
        opc2 = validarEnteroRango(1,2);
    } while (opc2 == 1);
    return 0;
}
