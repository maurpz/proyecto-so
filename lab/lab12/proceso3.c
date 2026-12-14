#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    key_t clave = ftok("/bin/ls", 34);
    int semid = semget(clave, 3, 0600);

    if (semid == -1) {
        perror("Error al obtener semaforos");
        return 1;
    }

    struct sembuf esperar = {2, -1, 0};
    struct sembuf liberar = {0, 1, 0};

    for (int i = 0; i < 5; i++) {
        semop(semid, &esperar, 1);

        printf("Proceso 3 | PID: %d | Turno: %d\n",
               getpid(), i + 1);

        sleep(1);

        semop(semid, &liberar, 1);
    }

    return 0;
}