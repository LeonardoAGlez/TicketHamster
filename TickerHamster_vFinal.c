/*Proyecto Final (Ticket Hamster):
████████╗██╗░█████╗░██╗░░██╗███████╗████████╗  ██╗░░██╗░█████╗░███╗░░░███╗░██████╗████████╗███████╗██████╗░
╚══██╔══╝██║██╔══██╗██║░██╔╝██╔════╝╚══██╔══╝  ██║░░██║██╔══██╗████╗░████║██╔════╝╚══██╔══╝██╔════╝██╔══██╗
░░░██║░░░██║██║░░╚═╝█████═╝░█████╗░░░░░██║░░░  ███████║███████║██╔████╔██║╚█████╗░░░░██║░░░█████╗░░██████╔╝
░░░██║░░░██║██║░░██╗██╔═██╗░██╔══╝░░░░░██║░░░  ██╔══██║██╔══██║██║╚██╔╝██║░╚═══██╗░░░██║░░░██╔══╝░░██╔══██╗
░░░██║░░░██║╚█████╔╝██║░╚██╗███████╗░░░██║░░░  ██║░░██║██║░░██║██║░╚═╝░██║██████╔╝░░░██║░░░███████╗██║░░██║
░░░╚═╝░░░╚═╝░╚════╝░╚═╝░░╚═╝╚══════╝░░░╚═╝░░░  ╚═╝░░╚═╝╚═╝░░╚═╝╚═╝░░░░░╚═╝╚═════╝░░░░╚═╝░░░╚══════╝╚═╝░░╚═╝
Integrantes del equipo 3: 
-Leonardo Alvarez Gonzalez Matrícula: 202258726  Correo electronico: leonardo.alvarezg@alumno.buap.mx
-Dayra Diaz Serrano        Matrícula: 202260345  Correo electronico: dayra.diazs@alumno.buap.mx
-Carlo I. Santos Cabrera   Matrícula: 202253763  Correo electronico: carlo.santosc@alumno.buap.mx
-Osiris Silva García       Matrícula: 202254106  Correo electronico: osiris.silva@alumno.buap.mx   */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include <math.h>

#define TAM_ARRAY_SEATS 16 	/*Esto nos ayuda a indicar el tamaño de asientos que va a tener en total la matriz*/


#define NUM_AREAS 3 	/*Esto indica la cantidad de areas que van a haber*/
#define MAX_COLUMNS 4 	/*Inifica la cantidad de Columnas que va a tener la matriz*/
#define TAM_FOLIOS 4 	/*Infica la dimension de los FOlios*/
#define MAX_TICKETS 8 //Indica el número máximo de boletos que una persona puede comprar

int nTickets=0; //variable que guardará el numero de boletos comprado por el usuario
int id_area=0; /*Variable que indicara el área*/

/*Se realiza la definición de valores fijos, se realiza de esta forma, para ahorrar tiempo  y en caso de cambio sea más fácil editar*/
	/*Aquí se define de la cantidad de asientos por categoría*/
#define GOLDEN_SEATS_DEFAULT 10 	/*Define la cantidad máxima de asientos en la zona Golden*/
#define GENERAL_SEATS_DEFAULT 10 	/*Define la cantidad máxima de asientos en la zona General*/
//#define PLATINUM_TOTAL_SEATS_GREEN 80 	/*Define la cantidad máxima de asientos en la zona Platinum apartado verde*/
//#define PLATINUM_TOTAL_SEATS_ORANGE 160 	/*Define la cantidad máxima de asientos en la zona Platinum apartado naranja*/
#define PLATINUM_SEATS_DEFAULT 16 //Declara y asigna el número de asientos disponibles en cada area Platinum
	/*Aquí se define los costos por boleto*/
#define GOLDEN_PRICE 5000 /*Define el costo de los boletos categoría Dorada*/
#define GENERAL_PRICE 3000 /*Define el costo de los boletos categoría General*/
#define PLATINUM_PRICE 1500 /*Define el costo de los boletos categoría Platinum*/
	/*Se define los nombres por apartado*/
#define GENERAL_NAME "General"
#define GOLDEN_NAME "Golden"
#define PLATINUM_NAME "Platino"

void Titulo(){	/*Para hacer algo más estético se presenta este titulo al inicio del programa*/
	printf("88888888888 d8b          888               888        888    888                                 888\n");
	printf("    888     Y8P          888               888        888    888                                 888\n");
	printf("    888                  888               888        888    888                                 888\n");
	printf("    888     888  .d8888b 888  888  .d88b.  888888     8888888888  8888b.  88888b.d88b.  .d8888b  888888  .d88b.  888d888 \n");
	printf("    888     888 d88P     888 .88P d8P  Y8b 888        888    888     '88b 888 '888 '88b 88K      888    d8P  Y8b 888P\n");
	printf("    888     888 888      888888K  88888888 888        888    888 .d888888 888  888  888 'Y8888b. 888    88888888 888\n");
	printf("    888     888 Y88b.    888 '88b Y8b.     Y88b.      888    888 888  888 888  888  888      X88 Y88b.  Y8b.     888\n");
	printf("    888     888  'Y8888P 888  888  'Y8888   'Y888     888    888 'Y888888 888  888  888  88888P'  'Y888  'Y8888. 888\n");

}

struct suserInfo{ 	/*Matriz encargada de almacenar los datos del usuario*/
	char Name[20];
	char ApellidoP[10];
	char ApellidoM[10];
	char Address[50];
	char Email [30];
	int FolioTicket[8][TAM_FOLIOS];
	
}userData; 	/*Así es como se llama la variable*/

struct splatinumSeats{ 	/*Esta estructura es para el área plateada y se encarga de dividirla en las secciones que se requieran*/
	int greenA[PLATINUM_SEATS_DEFAULT];
	int greenB[PLATINUM_SEATS_DEFAULT];
	int greenC[PLATINUM_SEATS_DEFAULT];
	int orangeA[PLATINUM_SEATS_DEFAULT];
	int orangeB[PLATINUM_SEATS_DEFAULT];
	int orangeC[PLATINUM_SEATS_DEFAULT];
}platinumSeats; 	/*Así es como se llama la variable*/

struct sgoldenCount{	/*Aquí se van almacenar los asientos disponibles del área dorada*/
	int seats[GOLDEN_SEATS_DEFAULT];
}goldenCount; 	/*Así es como se llama la variable*/

struct sgeneralCount{	/*Aquí se van almacenar los asientos disponibles del área general*/
	int seats[GENERAL_SEATS_DEFAULT];
}generalCount;	/*Así es como se llama la variable*/

/*Modulos para la creación y rellenado de esta la primera  vez*/
void CreatingGeneralFile(FILE *General){ 		//Este apartado se encarga de la verificicación de la existencia del archivo
    General=fopen("general_count.bin","rb");	//En caso de que no exista se crea
    if(!General){
        General = fopen("general_count.bin","wb");	/*Los archivos están creados en modo binario*/
        printf("\nArchivo creado. \n");
    }else{
        printf("\n El fichero general_count.bin ya existe. \n");
    }
    fclose(General);	
    return;
}
void CreatingGoldenFile(FILE *Dorado){ 		//Este apartado se encarga de la verificicación de la existencia del archivo
    Dorado=fopen("golden_count.bin","rb");	//En caso de que no exista se crea
    if(!Dorado){
        Dorado = fopen("golden_count.bin","wb"); 	/*Los archivos están creados en modo binario*/
        printf("\nArchivo creado. \n");
    }else{
        printf("\n El fichero ya existe. \n");
    }
    fclose(Dorado);
    return;
}
void FillingGeneralFile(FILE *General){  /*Aquí por unica vez se va a llenar el archivo, para que posteriormente sea modificable*/
    General=fopen("general_count.bin","wb");	/*Se abre el fichero con w para poder escribir*/
    for (int i=0; i<GENERAL_SEATS_DEFAULT;i++){ 	/*Los archivos están creados en modo binario*/
    	generalCount.seats[i]=0; 	
	}
	fwrite(&generalCount, sizeof(struct sgeneralCount),1, General); 	/*Aquí se usa el tamaño del struct sgeneralCount para hacer más práctico el llenado*/
	fclose(General);
	
}
void FillingGoldenFile(FILE *Dorado){  /*Aquí por unica vez se va a llenar el archivo, para que posteriormente sea modificable*/
    Dorado=fopen("golden_count.bin","wb");	/*Se abre el fichero con w para poder escribir*/
    for (int i=0; i<GOLDEN_SEATS_DEFAULT;i++){	/*Los archivos están creados en modo binario*/
    	goldenCount.seats[i]=0;
	}
	fwrite(&goldenCount, sizeof(struct sgoldenCount),1, Dorado);	/*Aquí se usa el tamaño del struct sgoldenCount para hacer más práctico el llenado*/
	fclose(Dorado);
	
}
void AssignGeneralFolio(FILE *General, int id_section){  /*Este apartado se encarga de actualizar la cantidad de boletos vendidos*/
    General=fopen("general_count.bin","r+b");	/*Los archivos están creados en modo binario*/
    int folio[TAM_FOLIOS]; 	/*Aquí se genera el protocolo de asignación de Folios*/
    folio[0]=id_section; 	/*El primer número a asignar es el de identificación de Área */
    folio[1]=0;	/*Estos ceros son por practicidad ya que si hay más boletos se quitan estos ceros para almacenar más boletos */
    folio[2]=0;
    for (int i=0;i<nTickets;i++){ 
    	for(int j=0;j<GENERAL_SEATS_DEFAULT;j++){		/*Dependiendo el número de boleto este se va a ir asignando de forma progresiva*/
	    	if(generalCount.seats[j]==0){
		    	folio[3]=j;
		    	generalCount.seats[j]=1;
		    	j=GENERAL_SEATS_DEFAULT;
		    	for (int k=0;k<TAM_FOLIOS;k++){
		    		userData.FolioTicket[i][k]=folio[k];
				}	
			}
		}
	}
	if(nTickets<8){		//Termina de rellenar los folios restantes en ceros
		for (int i=nTickets; i<8; i++){
			for (int j=0; j < TAM_FOLIOS; j++){
				userData.FolioTicket[i][j] = 0; 	/*Esto lo hace para que el usuario tenga los que le faltan disponibles*/
			}
		}	
	}
	fclose(General);	   
}
void AssignGoldenFolio(FILE *Dorado, int id_section){  /*Este apartado se encarga de actualizar la cantidad de boletos vendidos*/
    Dorado=fopen("golden_count.bin","r+b");	/*Los archivos se abren en modo binario*/
    int folio[TAM_FOLIOS];	/*Aquí se genera el protocolo de asignación de Folios*/
    folio[0]=id_section; 	/*El primer número a asignar es el de identificación de Área */
    folio[1]=0;	/*Estos ceros son por practicidad ya que si hay más boletos se quitan estos ceros para almacenar más boletos */
    folio[2]=0;
    for (int i=0;i<nTickets;i++){ 
    	for(int j=0;j<GOLDEN_SEATS_DEFAULT;j++){	/*Dependiendo el número de boleto este se va a ir asignando de forma progresiva*/
	    	if(goldenCount.seats[j]==0){
		    	folio[3]=j;
		    	goldenCount.seats[j]=1;
		    	j=GOLDEN_SEATS_DEFAULT;
		    	for (int k=0;k<TAM_FOLIOS;k++){
		    		userData.FolioTicket[i][k]=folio[k];
				}	
			}
		}
	}
	if(nTickets<8){		//Termina de rellenar los folios restantes en ceros
		for (int i=nTickets; i<8; i++){
			for (int j=0; j < TAM_FOLIOS; j++){
				userData.FolioTicket[i][j] = 0; 	/*Esto lo hace para que el usuario tenga los que le faltan disponibles*/
			}
		}	
	}
	fclose(Dorado);	   
}
/*
void mostrarMatrizDorada(FILE *Dorado){	//Version 2
    char cadena[3];    //Este apartado se encarga de almacenar la cadena donde se encuentra la información
    int cadena_num; //Esta variable almacena el valor de la cadena
	Dorado=fopen("area_dorada.txt","r");
	if(Dorado==NULL){
		printf("\nError de apertura de archivo");
	}else{	//Este apartado se va a encargar en leer y almacenar los valores del archivo
		fseek(Dorado, 0, SEEK_SET);    //Esto lo que hace es movernos al punto donde se encuentran los datos 
        fgets(cadena, 3,Dorado);   //Aquí se almacena el contenido
        cadena_num = atoi(&cadena); //Aquí se realiza la conversión de cadena a dato
        if(cadena_num<10){  //Si es menor a diez se aplica esta función
            printf("==================\n"); //Se imprime de forma estetica los datos
            printf("|Vendidos| Total |\n");
            printf("==================\n");
            printf("|  00%d   |  %d  |\n", cadena_num,GOLDEN_SEATS_DEFAULT);
            printf("==================\n");
        }
        else{
            if(cadena_num<100){ //Si es menor a cien se aplica esta función
                printf("==================\n"); //Se imprime de forma estetica los datos
                printf("|Vendidos| Total |\n");
                printf("==================\n");
                printf("|  0%d   |  %d  |\n", cadena_num,GOLDEN_SEATS_DEFAULT);
                printf("==================\n");
            }
            else{   //Si es mayor que cien se aplica esto
            if(cadena_num<GOLDEN_SEATS_DEFAULT){
                printf("==================\n"); //Se imprime de forma estetica los datos
                printf("|Vendidos| Total |\n");
                printf("==================\n");
                printf("|  %d   |  %d  |\n", cadena_num,GOLDEN_SEATS_DEFAULT);
                printf("==================\n");}
            else{
                printf("=TODO Esta VENDIDO\n");
                printf("==================\n"); //Se imprime de forma estetica los datos
                printf("|Vendidos| Total |\n");
                printf("==================\n");
                printf("|  %d   |  %d  |\n",GOLDEN_SEATS_DEFAULT,GOLDEN_SEATS_DEFAULT);
                printf("==================\n");
            }
            }
        }
    }fclose(Dorado);	
}*/


void CreatingPlatinumFile(FILE *Platinum){ 		/*Este apartado se encarga de la verificicación de la existencia del archivo*/
    Platinum=fopen("seccion_platinum.bin","r+b");	/*En caso de que no exista se crea*/
    if(!Platinum){
        Platinum = fopen("seccion_platinum.bin","wb");
        printf("\nArchivo creado. \n");
    }else{
        printf("\n El fichero ya existe. \n");
    }
    fclose(Platinum);
    return;
}


void FillingPlatinumSeats(FILE *Platinum){  /*Aquí por unica vez se va a llenar el archivo, para que posteriormente sea modificable*/
    
    int i;
    for (i = 0; i < TAM_ARRAY_SEATS; i++){	/*Lo llena con puro 0 ya que están vacios*/

    	platinumSeats.greenA[i]=0;
    	platinumSeats.greenB[i]=0;
    	platinumSeats.greenC[i]=0;
    	platinumSeats.orangeA[i]=0;
    	platinumSeats.orangeB[i]=0;
    	platinumSeats.orangeC[i]=0;
    	
    }    	    
    Platinum=fopen("seccion_platinum.bin","wb");	/*Se abre el fichero con w para poder escribir*/
    fflush(stdin);
	fwrite(&platinumSeats, sizeof (struct splatinumSeats),1,Platinum);	/*Permite llenar la cantidad necesario en el archivo*/
	fclose(Platinum);	
}

int ShowPlatinumSeats(FILE *Platinum,int id_seccion, int available){	//Muestra los asientos naranja o verde
	int exit, l = 0, conversiones[2], nuevo_Valor, opcion, col, folio[TAM_FOLIOS];	/*Asignación de variables locales*/
	char fila, k;
	folio[0]=id_seccion;	/*Se asigna su respectivo número de seccion*/
	folio[1]=id_area;		/*Se agigna su respectivo número de area*/
	Platinum = fopen("seccion_platinum.bin","r+b");
	fread(&platinumSeats,sizeof(struct splatinumSeats),1,Platinum);	/*Dependiendo de la selcción del usuario es el área y seccion direccionada*/
	/*Apartado de estética*/
    printf("\n\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
    printf("\n\t\t\t\t	|               Boletos              |");
    printf("\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
	do{	/*Ciclo para indicar la cantidad de boletos deseada*/
	    printf("\n\n\t\t\t\t\tEscriba el numero de boletos: ");
	    scanf("%d",&nTickets);
	    if (nTickets>MAX_TICKETS){	/*Dependiendo de los boletos que usuario quiera y tenga todavía disponibles serán los que se le venderán*/
	    	printf("\n\t\t\t\t\tLo sentimos, solo puede adquirir 8 boletos max. por persona.\n");
	    	printf("\n\t\t\t\t\tPor favor, intentalo de nuevo.");
	    	Sleep(2500);
		}else if(available<nTickets){
			printf("\n\t\t\t\tLo sentimos, el valor ingresado, excede \n\t\t\t\t\tel numero de boletos disponibles en esta area");
			printf("\n\t\t\t\tPor favor, intentalo de nuevo.");
			
		}
	}while(nTickets>MAX_TICKETS||available<nTickets);
	
	
	if(Platinum==NULL){	/*Checamos si hay problemas con la apertura del archivo*/
		printf("\nError de apertura de archivo. Reportar al asistente tecnico");
	}else{	/*Este apartado se va a encargar en leer y almacenar los valores de la cadena*/
		while(l<nTickets){	/*En caso de que todo marche bien entramos al área de selección*/
			printf("\n\t\t\t\t\t  Seccion Platinum - ");
			if(id_area<4){
				printf("Area Verde %c", 64+id_area);
			}else{
				printf("Area Naranja %c", 61+id_area);;
			}
			printf("\n\t\t\t\t\t\t ");
			for(int i=0; i<MAX_COLUMNS;i++){
				printf("  %d",i+1); //Imprime el número clasificador de las columnas
			}
			k = 'A'; //Asignamos el caracter clasificador de filas
			for ( int j = 0; j < TAM_ARRAY_SEATS; j++ ){
				if( (j%MAX_COLUMNS)==0){
					printf("\n\t\t\t\t\t\t");
					printf("%c ",k);/*salto de linea y clasificador visual de filas*/
					k++;
				}
				switch(id_area){
					case 1:
						if(platinumSeats.greenA[j]==2){
								printf("[+]");
						}else if(platinumSeats.greenA[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 2:
						if(platinumSeats.greenB[j]==2){
								printf("[+]");
						}else if(platinumSeats.greenB[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 3:
						if(platinumSeats.greenC[j]==2){
							printf("[+]");
						}else if(platinumSeats.greenC[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
						
					case 4:
						if(platinumSeats.orangeA[j]==2){
							printf("[+]");
						}else if(platinumSeats.orangeA[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 5:
						if(platinumSeats.orangeB[j]==2){
							printf("[+]");
						}else if(platinumSeats.orangeB[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 6:
						if(platinumSeats.orangeC[j]==2){
							printf("[+]");
						}else if(platinumSeats.orangeC[j]==1){		/*Aqui pregunta si esta ocupado*/
							printf("[=]");	/*Si así lo imprime la casilla bloqueada*/
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					default:
					printf("Error: esto no deberia pasar °-°");
					break;	
				};					
			}
			exit=0;
			do{
				printf("\n\t\t\t\t\tPor favor, ingrese la FILA y COLUMNA de\n\t\t\t\t\tsu asiento %d",l+1);
			do{
				printf("\n\t\t\t\t\tFILA = ");
				fflush(stdin);
				scanf("%c", &fila);	/*Leemos la fila*/
				if(fila< 'A' || fila > k-1){
					printf("\n\t\t\t\t\tValor Invalido, vuelva a intentarlo");
				}
			}while(fila < 'A' || fila > k-1);
			
			folio[2]=fila-64;	/*Asignamos que fila tiene este asiento al folio*/
							
			do{
				printf("\n\t\t\t\t\tCOLUMNA = ");
				fflush(stdin);
				scanf("%d", &col);
				if(col<1||col>MAX_COLUMNS){	/*Selccionamos la columna aplicando los mismos principios usados en las líneas anteriores*/
					printf("\n\t\t\t\t\tValor Invalido, vuelva a intentarlo");
				}
				}while(col<1||col>MAX_COLUMNS);	
				folio[3]= col;	/*Decimos que columna tiene, asignandolo en el folio*/
				
				for (int i =0; i< TAM_FOLIOS; i++){		//Asignamos valores al arreglo de folio dentro de userData
					userData.FolioTicket[l][i]=folio[i];
				}		
				
				nuevo_Valor = (fila-65)*4+col;	//Conversion de posiciones en arreglo bidimensional a unidimensional
				/*Protocolo de identificación y conversión del estado de los asientos */
				switch(id_area){	//Cambiamos el valor del asiento elegido de 0 a 1	
					case 1:
						if(platinumSeats.greenA[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.greenA[nuevo_Valor-1]=2;
							exit=1;
						}
						
						break;
					case 2:
						if(platinumSeats.greenB[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.greenB[nuevo_Valor-1]=1;
							exit=1;
						}
					break;
					case 3:
						if(platinumSeats.greenC[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.greenC[nuevo_Valor-1]=1;
							exit=1;
						}
					break;	
					case 4:
						if(platinumSeats.orangeA[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.orangeA[nuevo_Valor-1]=1;
							exit=1;
						}
						break;
					case 5:
						if(platinumSeats.orangeB[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.orangeB[nuevo_Valor-1]=1;
							exit=1;
						}
						break;
					case 6:
						if(platinumSeats.orangeC[nuevo_Valor-1]==1){
							printf("\n\t\t\t\t\tLo sentimos. El lugar ya ha sido ocupado");
						}else{
							platinumSeats.orangeC[nuevo_Valor-1]=1;
							exit=1;
						}
						break;
					default:	/*Si aparece esto Dios ayudanos*/
						printf("Esto no deberia pasar, otra vez °o°");
						break;
					
				};
			}while(!exit);
			
			l++;
		}
		//Imprime los lugares finalmente elegidos
		system("cls");
		Titulo();
		printf("\n\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
    	printf("\n\t\t\t\t	|        Lugares Seleccionados       |");
    	printf("\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
		printf("\n\n\t\t\t\t\t");
		for(int i=0; i<MAX_COLUMNS;i++){
				printf("  %d",i+1); //Imprime el número clasificador de las columnas
			}
			k = 'A';
		for ( int j = 0; j < TAM_ARRAY_SEATS; j++){
			if( (j%MAX_COLUMNS)==0){
				printf("\n\t\t\t\t\t");
				printf("%c ",k);/*salto de linea y clasificador visual de filas*/
				k++;
			}
			switch(id_area){
				case 1:
						if(platinumSeats.greenA[j]==2){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
							platinumSeats.greenA[j]=1;
						}
						else if(platinumSeats.greenA[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
				break;
				case 2:
							if(platinumSeats.greenB[j]==1 && platinumSeats.greenB[nuevo_Valor-1]==1){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
						}
						else if(platinumSeats.greenB[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
				break;
				case 3:
							if(platinumSeats.greenC[j]==1 && platinumSeats.greenC[nuevo_Valor-1]==1){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
						}
						else if(platinumSeats.greenC[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 4:
							if(platinumSeats.orangeA[j]==1 && platinumSeats.orangeA[nuevo_Valor-1]==1){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
						}
						else if(platinumSeats.orangeA[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 5:
							if(platinumSeats.orangeB[j]==1 && platinumSeats.orangeB[nuevo_Valor-1]==1){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
						}
						else if(platinumSeats.orangeB[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					case 6:
							if(platinumSeats.orangeC[j]==1 && platinumSeats.orangeC[nuevo_Valor-1]==1){		/*Aqui pregunta si esta ocupado y es nueva seleccion*/
							printf("[+]");	/*Si así lo imprime la casilla bloqueada*/
						}
						else if(platinumSeats.orangeC[j]==1){	/*Aqui pregunta si solo esta ocupado */
							printf("[=]");	
						}else{
							printf("[ ]");	/*Si no, la imprime abierta*/
						}
					break;
					default:
					printf("Error: esto no deberia pasar °-°");
					break;	
			};			
		}
				
		if(nTickets<8){		//Termina de rellenar los folios restantes en ceros
			for (int i=nTickets; i<8; i++){
				for (int j=0; j < TAM_FOLIOS; j++){
					userData.FolioTicket[i][j] = 0; 
				}
			}	
		}
	}
	fclose(Platinum);
	do{		//Selección de opciones
		printf("\n\t\t\t\t	Desea seguir con el proceso de pago?");
		printf("\n\t\t\t\t	1. Si, seguir con la compra");
		printf("\n\t\t\t\t	2. Regresar");
		printf("\n\t\t\t\t	Elija una opcion: ");
		scanf("%d", &opcion);
		switch(opcion){
			case 1:
				
					fclose(Platinum);
				return 1;
			break;
			case 2:
				
				return 0;
			break;
			default:
				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
			break;
		}
	}while(true);
}  
/*Hasta aquí llegan los modulos de creación de ficgeros y muestra de matrices*/

/*Aqui inicia los módulos de interfaz de Usuario*/

int availableSections(){
	int opcion;	/*Variable Local	/*Además apartado encargado de elegir la sección*/
    printf("\n\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
    printf("\n\t\t\t\t	|        Secciones disponibles       |");
    printf("\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
    printf("\n\n\t\t\t\t	======================================");
    printf("\n\t\t\t\t	|           SECCION GENERAL          |");
    
    printf("\n\t\t\t\t	======================================");
    printf("\n\t\t\t\t	|           SECCION GOLDEN           |");
    
    printf("\n\t\t\t\t	======================================");
    printf("\n\t\t\t\t	|           SECCION PLATINO          |");
    
    printf("\n\t\t\t\t	======================================");

	printf("\n\n\t\t\t\t	1. General");
	printf("\n\t\t\t\t	2. Golden");
	printf("\n\t\t\t\t	3. Platino");
	printf("\n\t\t\t\t	4.Regresar");
	printf("\n\n\t\t\t\t	Elija una opcion: ");
	scanf("%d", &opcion);
	return opcion;	
}

int chooseSectionUI(char zone[7], float cost,int totalSeats, int id_seccion, int available){	/*Seleccion de Seccion*/
	bool ban = false;	/*Variables locales*/
	int opcion;
    printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");	/*Apartado de varoles precompra*/
    printf("\n\t\t\t\t\t           Seccion: %s           ", zone);    
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    printf("\n\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t             Precio: $%.2f", cost);
    printf("\n\t\t\t\t\t======================================");
	
	if(available>0){	/*En caso de que una seccion se encuentre llena se notifica al usuario*/
		printf("\n\t\t\t\t\t|             Disponible               |");
		printf("\n\t\t\t\t\t======================================");
		
		 
	}else{
		printf("\n\t\t\t\t\t|              Agotados                |");
		printf("\n\t\t\t\t\t======================================");
	}
   do{	/*En este apartado sucede la magia de decir que cantidad de boletos quiere una persona*/
   		if(available>0){
    	printf("\n\n\t\t\t\t\t1. Comprar boletos");
		}
		printf("\n\t\t\t\t\t2. Regresar");
    	printf("\n\t\t\t\t\tElija una opcion: ");
    	scanf("%d",&opcion);
    	switch(opcion){
    		case 1: 
				if(available>0){	
	    			do{
	    				printf("\n\n\t\t\t\t\tEscriba el numero de boletos: ");
	    				scanf("%d", &nTickets);
	    				if (nTickets<0||nTickets>8){	/*En caso de que diga que quiere más de 8 se notifica al usuario que no puede*/
	    					printf("\n\t\t\t\t\tLo sentimos, solo puede adquirir 8 boletos max.\n\t\t\t\t\t por persona.");
	    					printf("\n\t\t\t\t\tPor favor, intnetelo de nuevo.");
						}else if(nTickets>available){	/*Y si pide más boletos de los que hay también notifica al usuario*/
							printf("\n\t\t\t\t\tLo sentimos, la cantidad de boletos ingresada, excede \n\t\t\t\t\tel numero de asientos disponibles");
							printf("\n\t\t\t\t\tPor favor, intentelo de nuevo.");
						}
					}while(nTickets<0||nTickets>8||nTickets>available);	/*Este ciclo se repetira hasta que cumpla con las normas y disponibilidades*/
					return 1;
				}else{
					printf("\n\t\t\t\t\tOpcion Invalida. Vuelva a intentarlo.");
				}
				break;
			case 2:	/*Regresa al menú si el usuario lo indica*/
				printf("\n\t\t\t\t\tRegresando...");
				Sleep(2000);
				return 0;
				break;
			default:
				printf("\n\t\t\t\t\tOpcion Invalida. Vuelva a intentarlo.");
				break;		
		}
   }while(true);   
}

int PlatinumSectionUI(FILE *Platinum, char zone[7], int *available){
	int i = 0, j=0, count=0, exit=0;
	int countA=0, countB=0, countC=0, countOA=0, countOB=0, countOC=0;
	bool ban;
	ban = false;
	int opcion;
	Platinum = fopen("seccion_platinum.bin","rb");
	if(!Platinum){
		printf("\t\t\t\t\tError: no se ha encontrado el fichero: \n\t\t\t\t\tseccion_platinum.bin. Llame a soporte tecnico");
		return 0;
	}
	fread(&platinumSeats, sizeof(struct splatinumSeats),1,Platinum);
    for (int i=0; i < PLATINUM_SEATS_DEFAULT;i++){	/*Este apartado nos permite conocer la cantiad de asientos disponibles en cada área*/
    	if(platinumSeats.greenA[i]==0){	
	   		countA++;
		}
    	if(platinumSeats.greenB[i]==0){
	   		countB++;
		}
    	if(platinumSeats.greenC[i]==0){
	   		countC++;
		}
	   	if(platinumSeats.orangeA[i]==0){
	   		countOA++;
		}
		if(platinumSeats.orangeB[i]==0){
	   		countOB++;		
		}
		if(platinumSeats.orangeC[i]==0){
	   		countOC++;
		}
	}
	do{
    	printf("\n\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");
    	printf("\n\t\t\t\t	|           Seccion: ");	/*Muestra al usuario las Áreas disponibles*/
    	int k = 0;
    	while(zone[k]!='\0'){
    		printf("%c", zone[k]);
    		k++;
    	}
		printf("         |");    
    	printf("\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --");

    	printf("\n\n\t\t\t\t	           Areas disponibles          ");
    	printf("\n\n\t\t\t\t	======================================");
    	
		if(countA!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|               Verde A              |");
			printf("\n\t\t\t\t	======================================");
		}

		if(countB!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|               Verde B              |");
			printf("\n\t\t\t\t	======================================");
		}

		if(countC!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|               Verde C              |");
			printf("\n\t\t\t\t	======================================");
		}		

		if(countOA!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|              Naranja A             |");
			printf("\n\t\t\t\t	======================================");
		}

		if(countOB!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|              Naranja B             |");
			printf("\n\t\t\t\t	======================================");
		}		


		if(countOC==0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
			printf("\n\t\t\t\t	|              Naranja C             |");
			printf("\n\t\t\t\t	======================================");
		}  
		 
   		printf("\n\n\t\t\t\t	Indica en que zona buscar asientos: ");
   		if(countA!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   1. Verde A");
		}
		if(countB!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   2. Verde B");
		}
		if(countC!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   3. Verde C");
		}
		if(countOA!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   4. Naranja A");
		}
		if(countOB!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   5. Naranja B");
		}
		if(countOC!=0){	/*En caso de que sea 0 no lo muestra, ya que eso significa que esta lleno*/
   			printf("\n\t\t\t\t\t   6. Naranja C");
		}
		printf("\n\t\t\t\t\t   7. Regresar");
    	printf("\n\t\t\t\t\t	Elija una opcion: ");
    	scanf("%d",&opcion);
    	switch(opcion){	/*Apartado encargado de leer el área que el usuario quiere*/
    		case 1:
    			if(countA==0){	/*Volvemos a verificar si hay asientos disponibles*/
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);
    				system("cls");
				}else{
					id_area=1;	/*Asigna el valor de id que se usara para el folio*/
					*available=countA;
					exit=1;
				}
			break;
			case 2:
    			if(countB==0){	/*Volvemos a verificar si hay asientos disponibles*/
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);
    				system("cls");
				}else{
					id_area=2;	/*Asigna el valor de id que se usara para el folio*/
					*available=countB;
					exit=1;
				}
			break;
			case 3:	/*Volvemos a verificar si hay asientos disponibles*/
    			if(countC==0){
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);	/*Asigna el valor de id que se usara para el folio*/
    				system("cls");
				}else{
					id_area=3;	/*Asigna el valor de id que se usara para el folio*/
					*available=countC;
					exit=1;
				}
			break;
			case 4:	/*Volvemos a verificar si hay asientos disponibles*/
    			if(countOA==0){
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);	
    				system("cls");
				}else{
					id_area=4;	/*Asigna el valor de id que se usara para el folio*/
					*available=countOA;
					exit=1;
				}
			break;
			case 5:	/*Volvemos a verificar si hay asientos disponibles*/
    			if(countOB==0){
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);
    				system("cls");
				}else{
					id_area=5;	/*Asigna el valor de id que se usara para el folio*/
					*available=countOB;
					exit=1;
				}
			break;
			case 6:	/*Volvemos a verificar si hay asientos disponibles*/
    			if(countOC==0){
    				printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo.");
    				Sleep(2500);
    				system("cls");
				}else{
					id_area=6;	/*Asigna el valor de id que se usara para el folio*/
					*available=countOC;
					exit=1;
				}
			break;
			case 7:	/*Opcion de Regresar al apartado anterior*/
				system("cls");
				printf("\n\t\t\t\t\tRegresando...");
				Sleep(1000);
			return 0;
			break;
			default:
				printf("\n\t\t\t\t\tOpcion invalida. Vuleva a intentarlo.");
				Sleep(2000);
				system("cls");
			break;
		}

   }while(!exit);
   fclose(Platinum);
   return 1;
}

int buyDetails(int nTickets, float cost, char zone[10], float *total){	/*Modulo encargado de la compra de los boletos*/
	int opcion;
	bool exit;
	/*Esta parte es la estética para la generación del ticket*/
    printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    printf("\n\t\t\t\t\t|          Detalle de compra         |");
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");

	printf("\n\t\t\t\t\tCargo adicional de entrega: Will Call");
	printf("\n\t\t\t\t\tAl adquirir tus boletos, puedes recogerlos\n\t\t\t\t\tel mismo dia del evento o recogerlos de\n\t\t\t\t\tinmediato en nuestros puntos de entrega");
	
	printf("\n\n\t\t\t\t\tCargo adicional: Ticket Protector");
	printf("\n\t\t\t\t\tSi no puedes asistir al evento por alguna\n\t\t\t\t\tenfermedad,accidentes viales, ect. Se te\n\t\t\t\t\treembolsara la totalidad de esta compra.");
	printf("\n\t\t\t\t\tConoce todos los detalles en tickethamster.com.mx");
	printf("\n\n\t\t\t\t\tCompra de boletos zona: %s", zone);
	printf("\n\t\t\t\t\tPrecio c/boletos............$%.2f", cost);
	printf("\n\t\t\t\t\tCantidad			(%d)", nTickets);
	printf("\n\t\t\t\t\tCargo Will Call...............$25.00");
	printf("\n\t\t\t\t\tCargo Ticket Protector........$149.00");
	*total = (cost*nTickets) + 25 + 149;
	printf("\n\t\t\t\t\t======================================");
	printf("\n\t\t\t\t\tTotal:				$%.2f", *total);
	do{
		printf("\n\n\t\t\t\t\tDesea seguir con la compra?");
		printf("\n\t\t\t\t\t1. Si, seguir");
		printf("\n\t\t\t\t\t2. Regresar");
		printf("\n\t\t\t\t\tElija una opcion: ");
		scanf("%d", &opcion);
		switch(opcion){	/*Ahora indica que es lo que quiere hacer el usuario y lo manda a otro modulo*/
			case 1:
				return 1;
			break;
			case 2:
				return 0;
			break;
			default:
				printf("\n\t\t\t\t\tOpcion invalida, vuelva a intentarlo.");
			break;
		}
	}while(true);
	
	
}

int userInformation(){	/*Apartado encargado de almacenar la información del comprador*/
	//Abre el archivo
    int opcion;
    printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    printf("\n\t\t\t\t\t|          Datos del cliente          |");
    
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    printf("\n\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t\tNombre: ");
    scanf("%s",userData.Name);
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t\tApellido Paterno: ");
    scanf("%s",userData.ApellidoP);
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t\tApellido Materno: ");
    scanf("%s",userData.ApellidoM);
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t======================================\n");
    printf("\t\t\t\t\t\tDireccion: ");
	fflush(stdin);
	fgets(userData.Address,30, stdin);     /*Debido a que es una cadena con espacios se lee de esta forma*/                         
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t======================================");
    printf("\n\t\t\t\t\t\tCorreo: ");
    scanf("%s",userData.Email);
    printf("\n\t\t\t\t\t======================================");
    do{
    	 printf("\n\n\t\t\t\t\tDesea proceder al pago?");
    	printf("\n\t\t\t\t\t\t1. Si, proceder al pago");
    	printf("\n\t\t\t\t\t\t2. Regresar");
    	printf("\n\t\t\t\t\tElije una opcion: ");
    	scanf("%d",&opcion);
    	switch(opcion){	/*Apartado para ver si el usuario se mantiene firme en comprarlo o no le alcanza el money*/
    		case 1:
    			return 1;
   	 		break;
    		case 2:
    			return 0;
    		break;
    		defaultf:
    			printf("\n\t\t\t\t\tOpcion invalida. Vuelva a intentarlo de nuevo.");
    			break;
		}
	}while(true);
   
}

void sleep (unsigned miliseconds){	/*Modulo encargado de crear los sleep, es decir hacer el efecto retardado de escritura*/
    Sleep(miliseconds);
}

/*Modulo de impresion de ticket*/
int facturacion(FILE *Fichero, float total){
    int hours, minutes, seconds, opcion;
     time_t now;
     time(&now);
     
    
    float  newTotal, cambio;
    int pago;
	float aux=0;
    newTotal = total;
    pago=0;
    cambio=0;
	printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    printf("\n\t\t\t\t\t	SISTEMA DE PAGO");
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    
    printf("\n\n\t\t\t\t\tBoletos:  (%d)\n", nTickets); 
	printf("\n\t\t\t\t\tMonto a Pagar: %.2f\n",total);	/*Notifica el total a pagar*/
	
	while(pago<newTotal){
		printf("\n\n\t\t\t\t\tIngresa el Pago en efectivo: ");
		fflush(stdin);
    	scanf("%d",&pago);
    	aux+=pago;
    	
    	if(pago<newTotal){	/*Este ciclo lo hace pagar hasta que termine*/
    		printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");
    		printf("\n\t\t\t\t\t	PAGO INCOMPLETO");
			printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");	
    		newTotal = newTotal-pago; 
        	printf("\n\t\t\t\t\t	Pago faltante: $%.2f\n",newTotal);
    	}else{
    		newTotal = newTotal-pago; 
		}
    	pago = 0;
	}
	
    if(pago>newTotal){
        cambio=pago-newTotal;	/*En caso que de dinero de más se le hace saber y se le da el cambio*/
    }
    if(pago==newTotal){
		cambio = 0;  	/*Si paga exacto solo da las gracias*/
    }
//Meter instruccion para generar folio para cada asiento
    system("cls");
    Titulo();
    char gracias[]="Gracias por su compra";
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");  
	printf("\n\t\t\t\t\t\t"); 
    for (int i =0; gracias[i]!='\0';i++){    	/*Apartado estettico para dar las gracias*/
        printf("%c", gracias[i]); 
    	sleep(50);
    }
    sleep(150);
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");   
    char ticket[]="Imprimiendo tu Ticket..."; 
    printf("\n\n\t\t\t\t\t\t");
    for (int i =0; ticket[i]!='\0';i++){    /*Apartado estettico para decir que se esta imprimiendo el ticket*/
        printf("%c", ticket[i]); 
    	sleep(100);
    }
	sleep(100);    
	system("cls");
	Titulo(); 
    printf("\n\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");  
    printf("\n\t\t\t\t\t		R E C I B O");
    printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");  
    printf("\n\n\t\t\t\t\tFolio(s): ");
    for(int i=0; i<MAX_TICKETS; i++){
    	if(userData.FolioTicket[i][0]!=0){	/*Le dice al usuario cuales son sus folios*/
    		for (int j=0;j<TAM_FOLIOS; j++){
    			printf("%d",userData.FolioTicket[i][j]);
			}
			printf(", ");
		}
	}
    printf("\n\t\t\t\t\tHora y Fecha: %s", ctime(&now));
    printf("\n\t\t\t\t\tNombre: ");
    int i=0;	/*Da el nombre del comprador*/
    while (userData.Name[i]!='\0') {
        printf("%c", userData.Name[i]);
        i++;
    }
    printf(" ");
    i = 0;	/*Con sus respetivos apellidos*/
    while (userData.ApellidoP[i]!='\0') {
        printf("%c", userData.ApellidoP[i]);
        i++;
    }
    printf(" ");
    i = 0;
    while (userData.ApellidoM[i]!='\0') {
        printf("%c", userData.ApellidoM[i]);
        i++;
    }	/*Hace un resumen de la compra*/
    	printf("\n\n\t\t\t\t\t-- - Taylor Swift : The Eras Tour - --");
        printf("\n\t\t\t\t\t Cantidad de boletos: (%d)\n",nTickets);
        printf("\n\t\t\t\t\t Total a Pagar: $%.2f\n",total);
        printf("\n\t\t\t\t\t Pago: $%.2f\n",aux);
        printf("\n\t\t\t\t\t Cambio: $%.2f\n",cambio);
        printf("\n\t\t\t\t\t--  --  --  --  --  --  --  --  --  --");  
               
	do{	/*Como último apartado de la compra se le pregunta al usuario que quiere hacer*/
		printf("\n\n\t\t\t\t\tQue desea hacer?");
		printf("\n\t\t\t\t\t 1. Regresar al menu");
		printf("\n\t\t\t\t\t 2. Salir");
		printf("\n\t\t\t\t\tElija una opcion: ");
		scanf("%d", &opcion);
		switch(opcion){
			case 1:
				return 1;
			break;
			case 2:
				return 0;
			break;
			default:
				printf("\n\t\t\t\t\tOpcion invalida, vuelva a intentarlo.");
			break;
		}
	}while(true);


}
/*Fin de la impresión de recibo*/

//Modulo para guardar datos de usuario
void saveUserDataGeneral(FILE *Fichero, FILE *Seats){	/*Apartado encargado de almacenar la información de los compradores de la seccion general*/
	Fichero = fopen("userData.bin","a+b");
	Seats = fopen("general_count.bin","r+b");
	if(!Fichero){
		printf("\nError: el Fichero user_Data.bin no se ha creado. Llame a soporte técnico.");
		system("pause");
	}
	if(!Seats){
		printf("Error: el Fichero general_count.bin no se ha creado. Llame a soporte técnico.");
        system("pause");
	}
	fwrite(&generalCount, sizeof(struct sgeneralCount),1, Seats);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Seats);
    fwrite(&userData, sizeof(struct suserInfo),1, Fichero);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Fichero);
}
void saveUserDataGolden(FILE *Fichero, FILE *Seats){	/*Apartado encargado de almacenar la información de los compradores de la seccion dorada*/
	Fichero = fopen("userData.bin","a+b");
	Seats = fopen("golden_count.bin","r+b");
	if(!Fichero){
		printf("\nError: el Fichero user_Data.bin no se ha creado. Llame a soporte técnico.");
		system("pause");
	}
	if(!Seats){
		printf("Error: el Fichero golden_count.bin no se ha creado. Llame a soporte técnico.");
        system("pause");
	}
	fwrite(&goldenCount, sizeof(struct sgoldenCount),1, Seats);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Seats);
    fwrite(&userData, sizeof(struct suserInfo),1, Fichero);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Fichero);
}
void saveUserDataPlatinum(FILE *Fichero, FILE *Seats){	/*Apartado encargado de almacenar la información de los compradores de la seccion dorada*/
	Fichero = fopen("userData.bin","a+b");
	Seats = fopen("seccion_platinum.bin","r+b");
	if(!Fichero){
        printf("Error: el Fichero user_Data.bin no se ha creado. Llame a soporte técnico.");
        system("pause");
    }
    if(!Seats){
        printf("Error: el Fichero seccion_platinum.bin no se ha creado. Llame a soporte técnico.");
        system("pause");
    }
    fwrite(&platinumSeats, sizeof(struct splatinumSeats),1, Seats);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Seats);
    fwrite(&userData, sizeof(struct suserInfo),1, Fichero);	/*Especificamente esta parte hace que se guarde la información*/
    fclose(Fichero);
}

void CancelarBoleto(FILE *General, FILE *Golden, FILE *Platinum, FILE *datosUsuario){	//Modulo cancelar boletos
	char email[30], res[5],name[20];
	int aux[4], opcion;
	int exit=0, exit_1=0,exit_2=0, nuevo_Valor;
	int count=0, folio=0;
	Golden = fopen("golden_count.bin","r+b");
	General = fopen("general_count.bin","r+b");
	Platinum = fopen("seccion_platinum.bin","r+b");
	datosUsuario = fopen("userData.bin","r+b");
	
	fread(&platinumSeats,sizeof(struct splatinumSeats),1,Platinum);
	fread(&goldenCount,sizeof(struct sgoldenCount),1,Golden);
	fread(&generalCount,sizeof(struct sgeneralCount),1,General);

				if(!datosUsuario){
        			printf("Error: el Fichero no se ha creado. Llame a soporte técnico.");
        			return;
    			}
    			printf("\nCancelar boletos\n");
    			printf("Ingresa el nombre y correo asociado: ");
    				printf("\nNombre: ");
    				fflush(stdin);
    				scanf("%s", name);
    				printf("\nCorreo: ");
    				fflush(stdin);
    				scanf("%s", email);
    			int k=0;
    			while(fread(&userData,sizeof(struct suserInfo),1, datosUsuario)==1){
    			 
    				if(strcmp(name,userData.Name)==0 && strcmp(email,userData.Email)==0){
    					
						system("cls");
						Titulo();
						printf("Nombre: %s %s %s",userData.Name,userData.ApellidoM,userData.ApellidoP);
						printf("Correo: %s",userData.Email);
						for(int i=0;i<MAX_TICKETS;i++){
							printf("\nFolio: ");
							if(userData.FolioTicket[i][0]!=0){
								for(int j=0;j<TAM_FOLIOS;j++){
									printf("%d",userData.FolioTicket[i][j]);
								}
							}
							printf("\tSeccion: ");
							switch(userData.FolioTicket[i][0]){
								case 0:
								break;
								case 1:
									printf("General");
								break;
								case 2:
									printf("Golden");
								break;
								case 3:
									printf("Platinum\tArea: ");
									switch(userData.FolioTicket[i][1]){
										case 1:
											printf("Verde A");
										break;
										case 2:
											printf("Verde B");
										break;
										case 3:
											printf("Verde C");
										break;
										case 4:
											printf("Narnaja A");
										break;
										case 5:
											printf("Naranja B");
										break;
										case 6:
											printf("Naranja C");
										break;
										default:
											printf("         ");
										break;
										
									}
									printf("\tAsientos: %c%d",userData.FolioTicket[i][2]+64,userData.FolioTicket[i][3]);
								break;
								default:
									printf("Esto no puede pasar :o");
								break;
							}
						}
						do{
							printf("\nIngrese el folio a cancelar (Numero por numero): ");
							for(int i=0;i<TAM_FOLIOS;i++){
								scanf("%d",&aux[i]);
							}
							
							int k=0;
							while(k<MAX_TICKETS && !exit_1){
								count=0;
								for(int j=0; j<TAM_FOLIOS;j++){
									if(aux[j]==userData.FolioTicket[k][j]){
										count++;
									}else{
										j=TAM_FOLIOS;
									}
									if(count==TAM_FOLIOS){
										j=TAM_FOLIOS;
										exit_1=1;
									}
								}
								k++;
							}
							if(count!=TAM_FOLIOS){
								printf("\nLo sentimos, el folio ingresado no existe.");
								exit=1;
							}else{
								do{
									printf("\nDesea proceder a la cancelacion del boleto con folio: ");
									for(int j=0; j<TAM_FOLIOS;j++){
										printf("%d",aux[j]);
									}
									printf("\n1. Si, proceder a la cancelacion");
									printf("\n2. No, regresar");
									printf("\nElija una opcion: ");
									scanf("%d",&opcion);
									switch(opcion){
										case 1:		
											if(userData.FolioTicket[k-1][0]==3){
												nuevo_Valor = ((userData.FolioTicket[k-1][2]-1)*4)+userData.FolioTicket[k-1][3];
												switch(userData.FolioTicket[k-1][1]){
													case 1:
														platinumSeats.greenA[nuevo_Valor-1]=0;
													break;
													case 2:
														platinumSeats.greenB[nuevo_Valor-1]=0;
													break;
													case 3:
														platinumSeats.greenC[nuevo_Valor-1]=0;
													break;
													case 4:
														platinumSeats.orangeA[nuevo_Valor-1]=0;
													break;
													case 5:
														platinumSeats.orangeB[nuevo_Valor-1]=0;
													break;
													case 6:
														platinumSeats.orangeC[nuevo_Valor-1]=0;
													break;
													default:
													break;
												}
												fseek(Platinum,-sizeof(struct splatinumSeats),SEEK_CUR);
												fwrite(&platinumSeats,sizeof(struct splatinumSeats),1,Platinum);
												
												//fclose(Platinum);
												//Platinum=fopen("seccion_platinum.bin","r+b");
												printf("Cancelacion de boleto platinum con exito");
											}else if(userData.FolioTicket[k-1][0]==2){
												nuevo_Valor=userData.FolioTicket[k-1][3];
												goldenCount.seats[nuevo_Valor]=0;
											
												fseek(Golden,-sizeof(struct sgoldenCount),SEEK_CUR);
												fwrite(&goldenCount,sizeof(struct sgoldenCount),1,Golden);
												printf("Cancelacion de boleto golden con exito");
											}else if(userData.FolioTicket[k-1][0]==1){
												nuevo_Valor=userData.FolioTicket[k-1][3];
												generalCount.seats[nuevo_Valor]=0;
												fseek(General,-sizeof(struct sgeneralCount),SEEK_CUR);
											    fwrite(&generalCount,sizeof(struct sgeneralCount),1,General);
												printf("Cancelacion de boleto general con exito");
											}
											for(int j=0;j<TAM_FOLIOS;j++){//Reescribe el folio en ceros
												userData.FolioTicket[k-1][j]=0;
											}
											
											exit=1;
											exit_2=1;
										break;
										case 2:
											exit=1;
											exit_2=1;
										break;
										default:
											printf("Opcion invalida. Vuelva a intentarlo");
											Sleep(2000);
									}
							fseek(datosUsuario,-sizeof(struct suserInfo),SEEK_CUR);
							fwrite(&userData,sizeof(struct suserInfo),1,datosUsuario);
								}while(!exit_2);		
							}
						}while(!exit);
						break;	

					}

				}
				if(strcmp(userData.Name,name)!=0 && strcmp(userData.Email,email)!=0){
						printf("\nEl nombre o correo no esta registrado. Volviendo al menu...");
						Sleep(2000);
						exit=0;
					}
	fclose(Platinum);
	fclose(Golden);
	fclose(General);
	fclose(datosUsuario);
	getch();
}
void mostrarDatosAdmin(FILE *UD, FILE *Golden,FILE *General, FILE *Platinum){	/*Como su nombre lo indica este modulo muestra todos lo datos*/
	UD = fopen("userData.bin","r+b");	/*Por eso abre los ficheros utilizados en todo el programa*/
	Golden = fopen("golden_count.bin","r+b");
	General = fopen("general_count.bin","r+b");
	Platinum = fopen("seccion_platinum.bin","r+b");
	
	int countA=0, countB=0, countC=0, countOA=0, countOB=0, countOC=0, countGen, countGol;
	if(!UD){
        printf("Error: el Fichero no se ha creado correctamente. Llame a soporte técnico.");
        return;
    }
    if(!General){
        printf("Error: el Fichero no se ha creado correctamente. Llame a soporte técnico.");
        return;
    }
    if(!Golden){
        printf("Error: el Fichero no se ha creado correctamente. Llame a soporte técnico.");
        return;
    }
    if(!Platinum){
        printf("Error: el Fichero no se ha creado correctamente. Llame a soporte técnico.");
        return;
    }
    fread(&generalCount,sizeof(struct sgeneralCount),1, General);	/*Esta parte en especifico es la que se encarga de leer*/
    for (int i=0; i<GENERAL_SEATS_DEFAULT; i++){
    	if(generalCount.seats[i]==1){
    		countGen++;
		}
	}
    printf("\n\n\t\t\t\t	--  --  --  --  --  - -  --  --  --  --  -- ");
	printf("\n\t\t\t\t	|     Resumen de datos Ticket Hamster     |");
	printf("\n\t\t\t\t	--  --  --  --  --  - -  --  --  --  --  -- ");
	printf("\n\n\t\t\t\t\t\t   - Seccion General -   ");
     printf("\n\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
        printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
        printf("\n\t\t\t\t\t\t==========================");
        printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countGen,GENERAL_SEATS_DEFAULT);
        printf("\n\t\t\t\t\t\t==========================");
	printf("\n");
	fread(&goldenCount,sizeof(struct sgoldenCount),1, Golden);	/*Esta parte en especifico es la que se encarga de leer*/
	for (int i=0; i<GOLDEN_SEATS_DEFAULT; i++){
    	if(goldenCount.seats[i]==1){
    		countGol++;
		}
	}
	printf("\n\n\t\t\t\t\t\t   - Seccion  Golden -   ");
    printf("\n\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countGol,GOLDEN_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n");
	fread(&platinumSeats,sizeof(struct splatinumSeats),1, Platinum);
	for (int i=0; i<PLATINUM_SEATS_DEFAULT; i++){
    	if(platinumSeats.greenA[i]==1){
    		countA++;
		}
		if(platinumSeats.greenB[i]==1){
    		countB++;
		}
		if(platinumSeats.greenC[i]==1){
    		countC++;
		}
		if(platinumSeats.orangeA[i]==1){
    		countOA++;
		}
		if(platinumSeats.orangeB[i]==1){
    		countOB++;
		}
		if(platinumSeats.orangeC[i]==1){
    		countOC++;
		}
	}
	printf("\n\n\t\t\t\t\t\t   - Seccion Platinum -  ");
	printf("\n\n\t\t\t\t\t\t       Area Verde A      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countA,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\n\t\t\t\t\t\t       Area Verde B      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countB,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\n\t\t\t\t\t\t       Area Verde C      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countC,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\n\t\t\t\t\t\t     Area Naranja A      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countOA,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\n\t\t\t\t\t\t     Area Naranja B      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countOB,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\n\t\t\t\t\t\t     Area Naranja C      ");
    printf("\n\t\t\t\t\t\t=========================="); //Se imprime de forma estetica los datos
    printf("\n\t\t\t\t\t\t|  Vendidos   |   Total  |");
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n\t\t\t\t\t\t|    00%d      |    %d    |", countOC,PLATINUM_SEATS_DEFAULT);
    printf("\n\t\t\t\t\t\t==========================");
    printf("\n");
     printf("\n\t\t\t\t\tDatos que vamos a vender a China >:)\n");
    fread(&userData, sizeof(struct suserInfo),1, UD);	/*Esta parte en especifico es la que se encarga de leer*/
    
    while(!feof(UD)){
    	printf("\n\t\t*************************************************************************************");
    	printf("\n\t\tNombre\tApellido Materno\tApellido Paterno\tDireccion\tCorreo");
        printf("\n\t\t%s\t%s\t\t\t%s\t\t\t%s\t\t%s",  userData.Name,userData.ApellidoM,userData.ApellidoP,userData.Address,userData.Email);
        printf("\n\t\t Folios:");
		for (int i =0; i < 8; i++){
        	for(int j=0; j < 4; j++){
        		printf("%d",userData.FolioTicket[i][j]);	/*imprimir folios*/
			}
			printf("\t");
	
		}
        fread(&userData,sizeof(struct suserInfo),1,UD); //Nos ubica en la siguiente posicion del registro,
        printf("\n\t\t*************************************************************************************\n");
    }
    fclose(General);
    fclose(Golden);
    fclose(UD);
    printf("\n\n\t\tPresione cualquier tecla para regresar al menu.");
    getch();
    
}

void mostrarDatos(struct suserInfo UD){
	printf("\n\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --  -- ");
	printf("\n\t\t\t\t	|            Datos de usuario            |");
	printf("\n\t\t\t\t	--  --  --  --  --  --  --  --  --  --  -- ");
	printf("\n\t\t\t\t\t Nombre: %s %s %s", UD.Name, UD.ApellidoM, UD.ApellidoP);
	printf("\n\n\t\t\t\t	==========================================");
	printf("\n\t\t\t\t\tFolio\tSeccion\t\tArea\t  Asiento");
	printf("\n\t\t\t\t	==========================================");
	for (int i =0; i< MAX_TICKETS; i++){
		if(UD.FolioTicket[i][0]!=0){
			printf("\n\t\t\t\t\t|");
			for(int j=0;j<TAM_FOLIOS;j++){
				printf("%d",UD.FolioTicket[i][j]);
			}
			printf("\t");
			if(UD.FolioTicket[i][0]==1){
				printf("General");
			}else if(UD.FolioTicket[i][0]==2){
				printf("Golden");
			}else if(UD.FolioTicket[i][0]==3){
				printf("Platinum");
				printf("\t");
				switch(UD.FolioTicket[i][1]){
					case 1:
						printf("VerdeA  ");
					break;
					case 2:
						printf("VerdeB  ");
					break;
					case 3:
						printf("VerdeC  ");
					break;
					case 4:
						printf("NaranjaA");
					break;
					case 5:
						printf("NaranjaB");
					break;
					case 6:
						printf("NaranjaC");
					break;
					default:
						printf("        ");
					break;
				}
				printf("\t");
				if(UD.FolioTicket[i][2]!=0){
					printf("%c",UD.FolioTicket[i][2]+64);
				}
				if(UD.FolioTicket[i][3]!=0){
					printf("%d",UD.FolioTicket[i][3]);
				}
				printf("|");
			}
					
		}
	}
	printf("\n\n\tIngrese cualquier tecla para regresar al menu.");
	getch();
}

void crearFichero(FILE *Fichero){	/*Apartado encargado de crear el fichero general de la información de los usuarios*/
    //Abre el archivo
    Fichero =fopen("userData.bin","rb");
    //Si no existe el archivo
    if(!Fichero){
        Fichero = fopen("userData.bin","wb");
    }
    fclose(Fichero);
    return;
}

//Modulo principal: La cabeza de todo
int main(int argc, char *argv[]) {	
	int id_secc;	/*Variable que permite conocer cual es la seccion  que quiere el usuario*/
	int opcion=0, opc_Section=0;	/*Estas variables se usan en el case 1 para evitar confusiones información*/
	int userAnswer, SecUserAnswer;	/*Variables usadas para selecciones en case 1*/
	int exit_1, exit_2, exit_3, exit_4, exit_5, exit_6;	/*Modulos que van a almacenar las respuestas de los modulos, dandonos a conocer si continuan o no*/
	float total;	/*Almacena el valor total de la compra*/
	int facturar;	/*Se usa para guardar un valor al momento de llamar el modulo y decir que todo salio bien y continuar el programa*/
	int exit = 0;	/*Nos permite salir*/
	int count;	/*Contador de boletos vendidos en todas las secciones*/
	char name[15], password[10], email[15];
	FILE *datosUsuario;	/*Forma de definir un fichero*/
	crearFichero(datosUsuario);	/*Crea el fichero de las información de los usuarios*/
	char folioS[8][TAM_FOLIOS];	/*Define las dimensiones*/
	
	
	
    	/*Este apartado se encarga de crear los archivos y rellenarlos de espacios vacios*/
		/*Esto solo se hace una vez*/
	FILE *golden;	/*Hace la asignación del apuntador para poder lo trabajar*/	
	golden =fopen("golden_count.bin","rb");	/*Nos permite leer el archivo*/
    //Si no existe el archivo
    if(!golden){	
        CreatingGoldenFile(golden);	/*Crea fichero o notifica si este ya existe*/
		FillingGoldenFile(golden);	/*Y en caso de no tener nada lo llena*/
    }
    
    fclose(golden);/*Cierra el archivo*/

	FILE *general;	/*Hace la asignación del apuntador para poder lo trabajar*/	
	general =fopen("general_count.bin","rb");	/*Nos permite leer el archivo*/
    //Si no existe el archivo
    if(!general){	
        CreatingGeneralFile(general);	/*Crea fichero o notifica si este ya existe*/
		FillingGeneralFile(general);	/*Y en caso de no tener nada lo llena*/
    }
    
    fclose(general);/*Cierra el archivo*/
    
     FILE *platinum;
    platinum =fopen("seccion_platinum.bin","rb");	/*Nos permite leer el archivo*/
    if(!platinum){	
        CreatingPlatinumFile(platinum);	/*Crea fichero o notifica si este ya existe*/
		FillingPlatinumSeats(platinum);	/*Y en caso de no tener nada lo llena*/
    }
    fclose(platinum);
    
	do{	
		system("cls");/*Limpia la abrumante información que puede quedar en la pantalla*/
		Titulo();
	    printf("\n\n\t\t\t\t	--  --  --  --  -- -- --  --  --  --  -- ");
	    printf("\n\t\t\t\t	|                Eventos               |");
	    printf("\n\t\t\t\t	--  --  --  --  -- -- --  --  --  --  -- ");
	    printf("\n\n\t\t\t\t	========================================");
	    printf("\n\t\t\t\t	|   FECHA: miercoles, 19 de Octubre    |");
	    printf("\n\t\t\t\t	|   HORA: 20:30 hrs                    |");
	    printf("\n\t\t\t\t	|   Taylor Swift: The Eras Tour        |");
	    printf("\n\t\t\t\t	|   Ciudad de Mexico, CDMX - Foro Sol  |");
	    printf("\n\t\t\t\t	========================================");
		printf("\n\n\t\t\t\t	1. Adquirir boletos");
		printf("\n\t\t\t\t	2. Mostrar informacion");
        printf("\n\t\t\t\t	3. Cancelar boletos");
		printf("\n\t\t\t\t	4. Salir");
		printf("\n\n\t\t\t\t	Elija una opcion: ");
		fflush(stdin);
		scanf("%d", &opcion);
		system("cls"); 
		switch(opcion){
			case 1:
				do{
					
					system("cls");
					Titulo();
					opc_Section = availableSections();		/*Modulo encargado de seleccionar el Área*/		
					switch(opc_Section){
						case 1: /*En caso de seleccionar el general manda a llamar a los siguiente modulos*/
							do{	/*Primero se verifica el estado del fichero*/
								id_secc = 1;
								count=0;
								general = fopen("general_count.bin","rb");
								fread(&generalCount,sizeof(struct sgeneralCount),1,general);	/*Lee toda su información*/
							    for (int i=0; i < GENERAL_SEATS_DEFAULT;i++){ 
							    	if(generalCount.seats[i]==0){	/*Este apartado nos ayuda a saber cuantos boletos hay disponibles*/
							    		count++;
									}
								}
								fclose(general);
								exit_3=2;	/*Para evitar confusiones se asigna un número a la variable*/
								system("cls");
								Titulo();	/*Va a decir cuantos boleots quiere comprar*/
								exit_2=chooseSectionUI(GENERAL_NAME,GENERAL_PRICE,GENERAL_SEATS_DEFAULT,id_secc, count);
								if(exit_2==1){	/*Si el usuario decidio proseguir con la compra sucede lo siguiente*/
									do{
										AssignGeneralFolio(general,id_secc);	/*Asiganción del Folio*/
										exit_4=2;
										system("cls");
										Titulo();
										exit_3=buyDetails(nTickets,GENERAL_PRICE,GENERAL_NAME,&total);	/*Compra del boleto*/
										if(exit_3==1){	/*Si decidi concretar la compra se pasa acá*/
											do{
												exit_5=2;
												system("cls");
												Titulo();
												exit_4=userInformation(); /*Se almacena su infomación */
												if(exit_4==1){	/*Ya que este lleno todos los campos*/
													system("cls");
													Titulo();
													exit_5=facturacion(general,total);	/*Genera el ticket de facturación*/
													saveUserDataGeneral(datosUsuario,general);	/*Y guarda toda la información*/
													if(exit_5==0){
														exit=1;
													}
												}
											}while(!exit_5);	/*en caso de que no quieran continuar nos saca acá*/
										}
									}while(!exit_4);
								}
							}while(!exit_3);
							exit_1=1;
						break;
						case 2: 	/*En caso de que quiera comprar un boleto dorado es acá*/
							do{
								id_secc = 2;
								exit_3=2;
								count = 0;
								golden = fopen("golden_count.bin","rb");
								fread(&goldenCount,sizeof(struct sgoldenCount),1,golden);	/*Lee el fichero*/
							    for (int i=0; i < GOLDEN_SEATS_DEFAULT;i++){
							    	if(goldenCount.seats[i]==0){	/*Cuenta cuántos asientos hay libres*/
							    		count++;
									}
								}
								fclose(golden);
								system("cls");
								Titulo();
								exit_2=chooseSectionUI(GOLDEN_NAME,GOLDEN_PRICE,GOLDEN_SEATS_DEFAULT,id_secc, count);	/*Le permite seleccionar cuantos boletos va a comprar*/
								if(exit_2==1){	/*En caso de que deé continuar lo manda aca*/
									do{
										AssignGoldenFolio(golden,id_secc);	/*Se le asigna un folio*/
										exit_4=2;
										system("cls");
										Titulo();
										exit_3=buyDetails(nTickets,GOLDEN_PRICE,GOLDEN_NAME,&total);	/*Lo manda al apartado de compra*/
										if(exit_3==1){
											do{
												exit_5=2;
												system("cls");
												Titulo();
												exit_4=userInformation();	/*Guarda la información del usuario*/
												if(exit_4==1){
													system("cls");
													Titulo();
													exit_5=facturacion(golden,total);	/*Le genera su ticket de facturación*/
													saveUserDataGolden(datosUsuario,golden);	/*Almacena toda su información*/
													if(exit_5==0){
														exit=1;
													}
												}
											}while(!exit_5);	/*en caso de que no quieran continuar nos saca acá*/
										}
									}while(!exit_4);	/*en caso de que no quieran continuar nos saca acá*/
								}
							}while(!exit_3);	/*en caso de que no quieran continuar nos saca acá*/
							exit_1=1;
						break;
						case 3: 	/*Apartado para el área platinum*/
							do{
								id_secc = 3;//Asigna el valor id de la sección
								exit_3=2;//Para evitar primer bucle
								system("cls");
								Titulo();
								exit_2 = PlatinumSectionUI(platinum,PLATINUM_NAME, &count);//Seleccion de area en Seccion Platinum
								if(exit_2==1){
									do{
										exit_4=2;//Evitmaos bucle
										
										system("cls");
										Titulo();
										exit_3 = ShowPlatinumSeats(platinum,id_secc, count);	/*Muestra el estado de los asientos (La matriz)*/
										if(exit_3==1){
											do{
												exit_5=2;//Para evitar segundo bucle
												system("cls");
												Titulo();
												exit_4 = buyDetails(nTickets, PLATINUM_PRICE, PLATINUM_NAME, &total);	/*Nos redirecciona al apartado de compra*/
											
												if(exit_4 == 1){
													do{	/*Si desea continuar prosigue aquí*/
														exit_6 = 2; //Para evitar tercer bucle
														system("cls");
														Titulo();
														exit_5=userInformation();	/*Leer la información del usuario*/
														if(exit_5==1){
															system("cls");
															Titulo();
															exit_6 = facturacion(datosUsuario,total);	/*Genera el ticket de factura*/
															saveUserDataPlatinum(datosUsuario, platinum);	/*Almacena la información*/
															if(exit_6==0){	
																exit = 1;
															}	
														}
													}while(!exit_6);	
												}else{
													exit_4=2;
													exit_3=0;												
												}
											}while(!exit_5);	/*en caso de que no quieran continuar nos saca acá*/
										}
									}while(!exit_4);	/*en caso de que no quieran continuar nos saca acá*/
								}
							}while(!exit_3);	/*en caso de que no quieran continuar nos saca acá*/
							exit_1=1;					
						break;
						case 4:
							exit_1 = 1;
						break;
						default:
						printf("\nValor invalido. Por favor intentalo de nuevo");
						Sleep(2500);
						exit_1=0;
						break;
					};					
				}while(!exit_1);
				break;
				
			case 2:                     /*Módulo para mostrar información de usuario*/
			exit = 1;
				datosUsuario = fopen("userData.bin","r+b");
				printf("\nIngresa los datos de usuario autorizado.");
				printf("\nNombre de usuario: ");
				scanf("%s",name);
				
				if(strcmp(name,"admin")==0){
					printf("\nPassword: ");
					fflush(stdin);
					scanf("%s", password);
					if(strcmp(password,"123")==0){
						system("cls");
						Titulo();
						mostrarDatosAdmin(datosUsuario, golden, general, platinum);
					}else{
						printf("Lo sentimos, la contrasenia es incorrecta. Saliendo...");
						Sleep(2000);
					}
					exit=0;
				}else{
					printf("Correo: ");
					fflush(stdin);
					scanf("%s", email);
					while(!feof(datosUsuario)&&exit==1){
						fread(&userData,sizeof(struct suserInfo),1,datosUsuario);
						if(strcmp(name,userData.Name)==0 && strcmp(email,userData.Email)==0){
							exit=0;
								system("cls");
								Titulo();		
								mostrarDatos(userData);	
						}
					}
					
					if(strcmp(name,userData.Name)!=0 && strcmp(email,userData.Email)!=0){
						printf("\nEl nombre o correo no esta registrado. Volviendo al menu...");
						Sleep(2000);
						exit=0;
					}
					fclose(datosUsuario);
				}
				
				break;
            case 3:
				CancelarBoleto(general, golden, platinum, datosUsuario);
			break;
			case 4:	/*Modulo de salida */
				exit = 1;
				char despedida[]="Gracias por usar TicketHamster.com. Vuelva pronto. :D";	/*Despedida*/
				for(int i=0; despedida[i]!='\0';i++){	/*COn estetica y flow*/
					printf("%c",despedida[i]);
					Sleep(100);
				}
				break;
			default:
				printf("\nOpcion invalida. Vuelva a intentarlo.");
				Sleep(2500);
				break;
		};
	}while(!exit);
	return 0;
}

