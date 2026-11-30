typedef struct {
    int id;
    char titulo[101];
    char autor[51];
    int anio;
    char estado[11];
} Libro;

int validarEnteroRango(int a, int b);
void leerCadena(char *cadena, int n);
void registrarLibro(Libro *libros, int *cont, int n, int *siguienteID);
void mostrarLibros(Libro *libros, int m, int n);
void buscarLibro(Libro *libros, int cont);
void actualizarEstado(Libro *libros, int cont);
void eliminarLibro(Libro *libros, int *cont);
int buscarID(Libro *libros, int cont, int id);
