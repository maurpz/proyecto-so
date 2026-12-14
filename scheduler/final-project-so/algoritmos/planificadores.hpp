#pragma once

#include "modelo.hpp"

Resultado fcfs(const std::vector<Proceso>& procesos);
Resultado roundRobin(const std::vector<Proceso>& procesos, Tiempo quantum);
Resultado porPrioridad(const std::vector<Proceso>& procesos);
Resultado hrrn(const std::vector<Proceso>& procesos);

// Cada turno guarda un tramo y avanza el tiempo del planificador.
inline void registrarTramo(Resultado& resultado, Tiempo& tiempo, int pid, Tiempo duracion) {
    resultado.tramos.push_back({pid, tiempo, tiempo + duracion});
    tiempo += duracion;
}
