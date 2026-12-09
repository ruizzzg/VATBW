#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int IDArchivo;
    char Nombre[30];  
    char Categoria[30]; 
    char Contenido[200];
    int Activo; 
}Archivo;

int t = 0;

int menu();
void creararchivo(Archivo *ar,Archivo *archivos);
void listararchivos(Archivo *ar, int i);
void leerarchivo(Archivo *ar);
void modificararchivo(Archivo *ar);
void guardaren_txt(Archivo ar);
int existeID(Archivo *ar, int id);
void eliminararchivo(Archivo **ar);
void guardarDatos(Archivo *ar);
void cargarDatos(Archivo **ar);
void mostrarPapelera(Archivo *ar);
void restaurarArchivo(Archivo *ar);
void vaciarPapelera(Archivo **ar);
void limpiarPantalla();
void pausar();

int main() {
    Archivo *archivos = NULL;
    Archivo *temp = NULL;
    int op;
	cargarDatos(&archivos);
    do {
        op = menu();
        switch (op) {
            case 1:
                temp = (Archivo *)realloc(archivos, (t + 1) * sizeof(Archivo));
                if(temp==NULL){
                	puts("Error de memoria");
				}
				else{
               	 	archivos = temp;	
                	creararchivo(&archivos[t],archivos);
                	t++;	
					guardarDatos(archivos);								
				}
                break;
            case 2:
                if (t == 0) puts("No hay archivos registrados\n");
                else listararchivos(archivos, 0);
                break;
            case 3:
                leerarchivo(archivos);
                break;
            case 4:
                modificararchivo(archivos);
                break;
    		case 5:
    			eliminararchivo(&archivos);
    			break;
    		case 6:
    			eliminararchivo(&archivos);
    			break;
			case 7:
   				mostrarPapelera(archivos);
    			break;
			case 8:
    			restaurarArchivo(archivos);
    			break;
			case 9:
    			vaciarPapelera(&archivos);
    			break;
            case 0:
                free(archivos);
                puts("Memoria liberada.");
                puts("Saliendo...........");
                break;
            default:
                puts("Opcion no valida");
        }
        if(op!=0){
        	pausar();
        	limpiarPantalla();
		}
    } while (op);
    return 0;
}

int menu() {
    int op;
    puts("Bienvenido al Gestor de Archivos .txt");
    puts("[1] Crear nuevo archivo .txt");
    puts("[2] Mostrar todos los archivos (Recursivo)");
    puts("[3] Leer contenido de un archivo .txt");
    puts("[4] Modificar contenido de un archivo");
    puts("[5] Eliminar archivo");
    puts("[6] Enviar a papelera");
	puts("[7] Ver papelera");
	puts("[8] Restaurar archivo");
	puts("[9] Vaciar papelera");
    puts("[0] Salir");
    printf("Total de archivos: %d\n", t);
    puts("Opcion: ");
    scanf("%d", &op);
    return op;
}

void guardaren_txt(Archivo ar) {
    FILE *fp;
    fp = fopen(ar.Nombre, "w");
    if (fp == NULL) {
        puts("Error al crear el archivo fisico");
        return;
    }
    fprintf(fp, "%s", ar.Contenido);
    fclose(fp);
}

void creararchivo(Archivo *ar,Archivo *archivos) {
	do{
    	puts("\nIngresa el ID del archivo");
    	scanf("%d", &ar->IDArchivo);
    	getchar();
		if(existeID(archivos, ar->IDArchivo)){
        	puts("\nERROR: El ID ya existe.");
    	}
	}while(existeID(archivos, ar->IDArchivo));
    puts("Ingresa el nombre del archivo (ej. tarea.txt)");
    scanf("%29[^\n]", ar->Nombre);
    getchar();
    puts("Ingresa la categoria");
    scanf("%29[^\n]", ar->Categoria);
    getchar();
    puts("Ingresa el texto del archivo");
    scanf("%199[^\n]", ar->Contenido);
    ar->Activo = 1;	
    guardaren_txt(*ar);
    puts("\nArchivo creado correctamente en memoria y disco.\n");
}

void listararchivos(Archivo *ar, int i) {
   	if(i == t) return;
	if(ar[i].Activo == 1){
        printf("\nID: %d\n",ar[i].IDArchivo);
        printf("Nombre: %s\n",ar[i].Nombre);
        printf("Categoria: %s\n",ar[i].Categoria);
        printf("-------------------\n");
    }
    listararchivos(ar,i+1);
}

void leerarchivo(Archivo *ar) {
    int i, id, encontrado = 0;
    char linea[200];
    FILE *fp;

    if (t == 0) {
        puts("\nNo hay registros\n");
        return;
    }
    puts("\nIngresa el ID del archivo a leer");
    scanf("%d", &id);

    for (i = 0; i < t; i++) {
        if (ar[i].IDArchivo == id) {
            fp = fopen(ar[i].Nombre, "r");
            if (fp != NULL) {
                printf("\n--- Contenido leido desde %s ---\n", ar[i].Nombre);
                while (fgets(linea, 200, fp) != NULL) {
                    printf("%s", linea);
                }
                puts("\n----------------------------------");
                fclose(fp);
            } else {
                puts("\nNo se pudo abrir el archivo .txt");
            }
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) {
        puts("\nArchivo no encontrado\n");
    }
}

void modificararchivo(Archivo *ar) {
    int i, id, encontrado = 0;
    if (t == 0) {
        puts("\nNo hay registros\n");
        return;
    }
    puts("\nIngresa el ID del archivo a modificar");
    scanf("%d", &id);
    getchar();

    for (i = 0; i < t; i++) {
        if (ar[i].IDArchivo == id) {
            puts("\nIngresa el nuevo texto para el archivo");
            scanf("%199[^\n]", ar[i].Contenido);
            guardaren_txt(ar[i]);
            guardarDatos(ar);
            puts("\nArchivo actualizado correctamente.\n");	
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) {
        puts("\nArchivo no encontrado\n");
    }
}

void eliminararchivo(Archivo **ar){
    int id,i,j;
    int encontrado = 0;
    if(t == 0){
        puts("\nNo hay archivos registrados");
        return;
    }
    puts("\nIngresa el ID del archivo a eliminar:");
    scanf("%d",&id);
    for(i = 0; i < t; i++){
   		if((*ar)[i].IDArchivo == id){
    	(*ar)[i].Activo = 0;
    	guardarDatos(*ar);
    	puts("\nArchivo enviado a la papelera.");
    	encontrado = 1;
    	break;
		}
    }
    if(!encontrado){
        puts("\nArchivo no encontrado.");
    }
}

void guardarDatos(Archivo *ar){
    FILE *fp;
    fp = fopen("archivos.dat", "wb");
    if(fp == NULL){
        puts("Error al guardar datos.");
        return;
    }
    fwrite(&t, sizeof(int), 1, fp);
    fwrite(ar, sizeof(Archivo), t, fp);
    fclose(fp);
}

void cargarDatos(Archivo **ar){
    FILE *fp;
    fp = fopen("archivos.dat", "rb");
    if(fp == NULL){
        return;
    }
    fread(&t, sizeof(int), 1, fp);
    *ar = (Archivo *)malloc(t * sizeof(Archivo));
    if(*ar == NULL){
        puts("Error de memoria.");
        fclose(fp);
        t = 0;
        return;
    }
    fread(*ar, sizeof(Archivo), t, fp);
    fclose(fp);
}

int existeID(Archivo *ar, int id){
    int i;
    for(i = 0; i < t; i++)
    {
        if(ar[i].IDArchivo == id)
        {
            return 1;
        }
    }
    return 0;
}

void mostrarPapelera(Archivo *ar){
    int i;
    puts("\n-----Papelera------");
    for(i=0;i<t;i++){
        if(ar[i].Activo == 0){
            printf("\nID: %d\n",ar[i].IDArchivo);
            printf("Nombre: %s\n",ar[i].Nombre);
        }
    }
}

void restaurarArchivo(Archivo *ar){
    int i,id;
    puts("\nIngrese el ID a restaurar:");
    scanf("%d",&id);
    for(i=0;i<t;i++){
        if(ar[i].IDArchivo == id && ar[i].Activo == 0){
            ar[i].Activo = 1;
            guardarDatos(ar);
            puts("\nArchivo restaurado.");
            return;
        }
    }
    puts("\nArchivo no encontrado.");
}

void vaciarPapelera(Archivo **ar){
    int i,j,k=0;
    Archivo *temp;
    for(i=0;i<t;i++){
        if((*ar)[i].Activo == 0){
            remove((*ar)[i].Nombre);
        }
    }
    for(i=0;i<t;i++){
        if((*ar)[i].Activo == 1){
            (*ar)[k++] = (*ar)[i];
        }
    }
    t = k;
    temp = realloc(*ar,t*sizeof(Archivo));
    if(temp != NULL || t == 0){
        *ar = temp;
    }
    guardarDatos(*ar);
    puts("\nPapelera vaciada.");
}

void pausar(){
	puts("\nPresione ENTER para continuar...");
	while(getchar()!='\n');
	getchar();
}
void limpiarPantalla(){
    system("cls");
}
