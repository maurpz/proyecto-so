#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>

union semun {
    int val;
};

int main() {
    key_t clave = ftok("/bin/ls", 34);
    int semid = semget(clave, 3, 0600 | IPC_CREAT);

    if (semid == -1) {
        perror("Error al crear semaforos");
        return 1;
    }

    union semun arg;

    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    arg.val = 0;
    semctl(semid, 1, SETVAL, arg);
    semctl(semid, 2, SETVAL, arg);

    struct sembuf esperar = {0, -1, 0};
    struct sembuf liberar = {1, 1, 0};

    for (int i = 0; i < 5; i++) {
        semop(semid, &esperar, 1);

        printf("Proceso 1 | PID: %d | Turno: %d\n",
               getpid(), i + 1);

        sleep(1);

        semop(semid, &liberar, 1);
    }

    return 0;
}