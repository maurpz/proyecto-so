#include "planificadores.hpp"

#include <algorithm>
#include <queue>

Resultado roundRobin(const std::vector<Proceso>& procesos, Tiempo quantum) {
    struct Trabajo {
        const Proceso& proceso;
        Tiempo pendiente;
    };

    Resultado resultado{"Round Robin", {}};
    std::queue<Trabajo> listos;
    Tiempo tiempo = 0;
    std::size_t siguiente = 0;

    auto recibirLlegadas = [&] {
        while (siguiente < procesos.size() && procesos[siguiente].llegada <= tiempo) {
            const auto& proceso = procesos[siguiente++];
            listos.push({proceso, proceso.rafaga});
        }
    };

    recibirLlegadas();
    while (!listos.empty() || siguiente < procesos.size()) {
        if (listos.empty()) {
            registrarTramo(resultado, tiempo, 0, procesos[siguiente].llegada - tiempo);
            recibirLlegadas();
        }

        auto trabajo = listos.front();
        listos.pop();
        const Tiempo turno = std::min(quantum, trabajo.pendiente);
        registrarTramo(resultado, tiempo, trabajo.proceso.pid, turno);
        trabajo.pendiente -= turno;

        // Las llegadas durante el turno entran antes que el proceso que vuelve a la cola.
        recibirLlegadas();
        if (trabajo.pendiente > 0) {
            listos.push(trabajo);
        }
    }
    return resultado;
}
