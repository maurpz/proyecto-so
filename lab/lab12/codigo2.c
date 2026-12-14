#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main() {
    key_t Clave;
    int Id_Semaforo;
    struct sembuf Operacion;
    int i;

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

    Operacion.sem_num = 0;
    Operacion.sem_op = 1;
    Operacion.sem_flg = 0;

    for (i = 0; i < 10; i++) {
        printf("Levanto Semaforo\n");

        if (semop(Id_Semaforo, &Operacion, 1) == -1) {
            perror("Error en semop");
            exit(EXIT_FAILURE);
        }

        sleep(1);
    }

    return 0;
}