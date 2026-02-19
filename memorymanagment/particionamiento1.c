#include <stdio.h>
#include <stdbool.h>

#define Memory_size 1024
#define Partitions 4
#define part_size Memory_size / Partitions /* calcula el tamaño de cada particion */

typedef struct{
    int process_id;/* id de proceso*/
    int size;
    bool occupied;

}Partition;
/*Representacion logica de memoria */
Partition memory[Partitions];


void initalize_mem(){
    for (int i = 0; i<Partitions;i++){

        memory[i].process_id =-1;
        memory[i].size = 0;
        memory[i].occupied = false;
        
    }
}
void print_mem(){

        printf("\nEstado de asignacion de memoria:");

    for (int i = 0; i<Partitions;i++){
        if(memory[i].occupied){
            printf("\nParticion %d,proceso %d (%d bytes)",i,memory[i].process_id,memory[i].size);
        }else{
            printf("\nParticion %d, libre \n",i);
        }



    }
}

void allocate_mem(int pid, int size){
    if ( size > part_size){
        printf("\nError: El proceso es demasiado grande para la particion\n");
        return;
    }
    // busqueda de un bloque de memoria libre -secuencial
    for (int i = 0; i<Partitions;i++){
        if (!memory[i].occupied){
            memory[i].process_id = pid;
            memory[i].size = size;
            memory[i].occupied = true;
            printf("\nProceso %d asignado a particion %d\n",pid,i);
            return;
        }
    }
    printf("\nError: No hay particiones libres\n");
    return;
}

void free_mem(int pid){
    for (int i = 0; i<Partitions;i++){
        if (memory[i].process_id == pid){
            memory[i].process_id = -1;
            memory[i].size = 0;
            memory[i].occupied = false;
            printf("\nProceso %d liberado de particion %d\n",pid,i);
            return;
        }
    }
}
int main (){

    //Prueba del sistema de particionamiento

    //Inicializacion de memoria
    initalize_mem();
    print_mem();

    //alojamiento de procesos
    allocate_mem(1,200);
    allocate_mem(2,300);

   //imprimimos
    print_mem();
    //libreamos un proceso
    free_mem(1);
    //imprimimos
    print_mem();

    return 0;
}

