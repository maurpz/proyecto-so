#include "planificadores.hpp"

Resultado fcfs(const std::vector<Proceso>& procesos) {
    Resultado resultado{"FCFS", {}};
    Tiempo tiempo = 0;

    // La lista llega ordenada por llegada: se consume en orden FIFO.
    for (const auto& proceso : procesos) {
        if (tiempo < proceso.llegada) {
            registrarTramo(resultado, tiempo, 0, proceso.llegada - tiempo);
        }
        registrarTramo(resultado, tiempo, proceso.pid, proceso.rafaga);
    }
    return resultado;
}
