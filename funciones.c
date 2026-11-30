#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "funciones.h"

int validarEnteroRango(int a, int b) {
    long num = 0;
    int val, c;
    char entrada[100], extra;
    do {
        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
            exit(0);
        if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
            while ((c = getchar()) != '\n' && c != EOF);
            val = 0;
        } else {
            char *fin;
            num = strtol(entrada, &fin, 10);
            val = fin != entrada && sscanf(fin," %c", &extra) != 1;
        }
        if (val != 1 || num < a || num > b)
            printf("Error: ingrese un entero entre %d y %d: ",a,b);
    } while (val != 1 || num < a || num > b);
    return (int)num;
}

void leerCadena(char *cadena, int n) {
    int len, c;
    do {
        if (fgets(cadena,n,stdin) == NULL)
            exit(0);
        len = strlen(cadena);
        if (len > 0 && cadena[len-1] == '\n') {
            cadena[len-1] = '\0';
        } else {
            c = getchar();
            if (c != '\n' && c != EOF) {
                while ((c = getchar()) != '\n' && c != EOF);
                printf("Error: maximo %d caracteres: ",n-1);
                continue;
            }
        }
        if (cadena[strspn(cadena," \t\r")] != '\0')
            return;
        printf("Error: ingrese un texto no vacio: ");
    } while (1);
}

void registrarLibro(Libro *libros, int *cont, int n, int *siguienteID) {
    int m = *cont;
    for (int i = m; i < m+n; i++) {
        printf("\nLibro %d:\n",i+1);
        libros[i].id = *siguienteID;
        printf("ID asignado: %d\n",libros[i].id);
        printf("Titulo: ");
        leerCadena(libros[i].titulo,101);
        printf("Autor: ");
        leerCadena(libros[i].autor,51);
        printf("Anio: ");
        libros[i].anio = validarEnteroRango(1,2026);
        strcpy(libros[i].estado,"Disponible");
        (*cont)++;
        (*siguienteID)++;
    }
}

void mostrarLibros(Libro *libros, int m, int n) {
    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    int anchoT = 6, anchoA = 5;
    for (int i = m; i < m+n; i++) {
        if ((int)strlen(libros[i].titulo) > anchoT)
            anchoT = strlen(libros[i].titulo);
        if ((int)strlen(libros[i].autor) > anchoA)
            anchoA = strlen(libros[i].autor);
    }
    printf("%-6s | %-*s | %-*s | %-6s | %s\n","ID",anchoT,"Titulo",anchoA,"Autor","Anio","Estado");
    for (int i = m; i < m+n; i++) {
        printf("%-6d | %-*s | %-*s | %-6d | %s\n",libros[i].id,
               anchoT,libros[i].titulo,anchoA,libros[i].autor,
               libros[i].anio,libros[i].estado);
    }
}

int buscarID(Libro *libros, int cont, int id) {
    for (int i = 0; i < cont; i++) {
        if (libros[i].id == id)
            return i;
    }
    return -1;
}

void buscarLibro(Libro *libros, int cont) {
    int opc, id, pos, encontrado = 0;
    char titulo[101];
    if (cont == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    printf("1. Buscar por ID\n2. Buscar por titulo\n>> ");
    opc = validarEnteroRango(1,2);
    if (opc == 1) {
        printf("ID: ");
        id = validarEnteroRango(1,INT_MAX);
        pos = buscarID(libros,cont,id);
        if (pos != -1) {
            mostrarLibros(libros,pos,1);
            encontrado = 1;
        }
    } else {
        printf("Titulo: ");
        leerCadena(titulo,101);
        for (int i = 0; i < cont; i++) {
            if (strcmp(libros[i].titulo,titulo) == 0) {
                mostrarLibros(libros,i,1);
                encontrado = 1;
            }
        }
    }
    if (encontrado == 0)
        printf("Libro no encontrado.\n");
}

void actualizarEstado(Libro *libros, int cont) {
    int id, pos;
    if (cont == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    printf("ID del libro: ");
    id = validarEnteroRango(1,INT_MAX);
    pos = buscarID(libros,cont,id);
    if (pos == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    if (strcmp(libros[pos].estado,"Disponible") == 0)
        strcpy(libros[pos].estado,"Prestado");
    else
        strcpy(libros[pos].estado,"Disponible");
    printf("Nuevo estado: %s\n",libros[pos].estado);
}

void eliminarLibro(Libro *libros, int *cont) {
    int id, pos;
    if (*cont == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    printf("ID del libro: ");
    id = validarEnteroRango(1,INT_MAX);
    pos = buscarID(libros,*cont,id);
    if (pos == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    for (int i = pos; i < *cont-1; i++)
        libros[i] = libros[i+1];
    (*cont)--;
    printf("Libro eliminado correctamente.\n");
}
