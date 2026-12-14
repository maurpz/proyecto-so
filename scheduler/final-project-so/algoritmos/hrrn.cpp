#include "planificadores.hpp"

#include <algorithm>

Resultado hrrn(const std::vector<Proceso>& procesos) {
    Resultado resultado{"HRRN", {}};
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

        auto razonRespuesta = [tiempo](const Proceso* proceso) {
            const Tiempo espera = tiempo - proceso->llegada;
            return 1 + static_cast<long double>(espera) / proceso->rafaga;
        };
        auto elegido = std::max_element(listos.begin(), listos.end(), [&](auto a, auto b) {
            return razonRespuesta(a) < razonRespuesta(b);
        });
        registrarTramo(resultado, tiempo, (*elegido)->pid, (*elegido)->rafaga);
        listos.erase(elegido);
    }
    return resultado;
}
