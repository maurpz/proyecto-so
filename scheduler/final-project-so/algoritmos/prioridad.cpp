#include "planificadores.hpp"

#include <algorithm>

Resultado porPrioridad(const std::vector<Proceso>& procesos) {
    Resultado resultado{"Prioridad", {}};
    std::vector<const Proceso*> listos;
    Tiempo tiempo = 0;
    std::size_t siguiente = 0;

    while (!listos.empty() || siguiente < procesos.size()) {
        if (listos.empty() && tiempo < procesos[siguiente].llegada) {
            registrarTramo(resultado, tiempo, 0, procesos[siguiente].llegada - tiempo);
        }
        while (siguiente < procesos.size() && procesos[siguiente].llegada <= tiempo) {
            listos.push_back(&procesos[siguiente++]);
        }

        // Gana el valor numérico menor. min_element conserva el primero en caso de empate.
        auto elegido = std::min_element(listos.begin(), listos.end(), [](auto a, auto b) {
            return a->prioridad < b->prioridad;
        });
        registrarTramo(resultado, tiempo, (*elegido)->pid, (*elegido)->rafaga);
        listos.erase(elegido);
    }
    return resultado;
}
