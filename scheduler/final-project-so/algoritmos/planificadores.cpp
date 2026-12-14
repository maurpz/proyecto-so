#include "planificadores.hpp"

std::vector<Resultado> planificar(const std::vector<Proceso>& procesos, Tiempo quantum) {
    return {fcfs(procesos), roundRobin(procesos, quantum), porPrioridad(procesos), hrrn(procesos)};
}
