#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdlib.h>
#include <stdio.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short int *array;
    struct seminfo *__buf;
};

int main() {
    key_t Clave;
    int Id_Semaforo;
    struct sembuf Operacion;
    union semun arg;
    int i = 0;

    Clave = ftok("/bin/ls", 33);

    if (Clave == (key_t)-1) {
        perror("No puedo conseguir clave de semaforo");
        exit(EXIT_FAILURE);
    }

    Id_Semaforo = semget(Clave, 10, 0600 | IPC_CREAT);

    if (Id_Semaforo == -1) {
        perror("No puedo crear semaforo");
        exit(EXIT_FAILURE);
    }

    arg.val = 0;

    if (semctl(Id_Semaforo, 0, SETVAL, arg) == -1) {
        perror("Error al inicializar semaforo");
        exit(EXIT_FAILURE);
    }

    Operacion.sem_num = 0;
    Operacion.sem_op = -1;
    Operacion.sem_flg = 0;

    while (1) {
        printf("Esperando Semaforo %d\n", i);

        if (semop(Id_Semaforo, &Operacion, 1) == -1) {
            perror("Error en semop");
            exit(EXIT_FAILURE);
        }

        printf("Salgo del Semaforo %d\n", i);
        i++;
    }

    return 0;
}