#include "modelo.hpp"

#include <algorithm>
#include <optional>
#include <regex>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace {

struct EntradaCPU {
    int cpu;
    Tiempo instante;
};

struct CambioCPU {
    EntradaCPU marca;
    int pidAnterior;
    std::string estadoAnterior;
    int pidSiguiente;
    std::string nombreSiguiente;
    int prioridadSiguiente;
};

struct ProcesoEnCaptura {
    Proceso proceso;
    std::optional<EntradaCPU> entrada;
    bool termino = false;
};

std::optional<CambioCPU> leerCambioCPU(const std::string& linea) {
    // De cada línea extraemos CPU, tiempo, proceso que sale y proceso que entra.
    static const std::regex formato(
        R"(\[([0-9]+)\].*?([0-9]+)\.([0-9]+): sched_switch: )"
        R"(prev_comm=.*? prev_pid=([0-9]+) prev_prio=-?[0-9]+ prev_state=(\S+) ==> )"
        R"(next_comm=(.*?) next_pid=([0-9]+) next_prio=(-?[0-9]+)\s*$)");
    std::smatch campos;
    if (!std::regex_search(linea, campos, formato)) {
        return std::nullopt;
    }

    std::string fraccion = campos[3];
    fraccion.resize(6, '0');
    const Tiempo instante = std::stoll(campos[2]) * 1'000'000 + std::stoll(fraccion);
    return CambioCPU{{std::stoi(campos[1]), instante},
                     std::stoi(campos[4]), campos[5],
                     std::stoi(campos[7]), campos[6], std::stoi(campos[8])};
}

std::optional<int> leerPidTerminado(const std::string& linea) {
    static const std::regex formato(
        R"(: sched_process_exit: .*? pid=([0-9]+) prio=-?[0-9]+\b)");
    std::smatch campos;
    if (std::regex_search(linea, campos, formato)) {
        return std::stoi(campos[1]);
    }
    return std::nullopt;
}

void cerrarTramo(ProcesoEnCaptura& registro, const EntradaCPU& salida) {
    if (registro.entrada && registro.entrada->cpu == salida.cpu &&
        registro.entrada->instante <= salida.instante) {
        const Tiempo inicio = registro.entrada->instante;
        registro.proceso.intervalos.push_back({salida.cpu, inicio, salida.instante});
        registro.proceso.rafaga += salida.instante - inicio;
    }
    registro.entrada.reset();
}

} // namespace

void prepararLlegadas(std::vector<Proceso>& procesos) {
    if (procesos.empty()) {
        throw std::runtime_error("La captura no contiene procesos completos con tiempo de CPU.");
    }

    std::sort(procesos.begin(), procesos.end(), [](const Proceso& a, const Proceso& b) {
        if (a.finObservado == b.finObservado) {
            return a.pid < b.pid;
        }
        return a.finObservado < b.finObservado;
    });

    const Tiempo primeraTerminacion = procesos.front().finObservado;
    for (auto& proceso : procesos) {
        proceso.llegada = proceso.finObservado - primeraTerminacion;
    }
}

std::vector<Proceso> leerTraza(std::istream& entrada, bool exigirMarcaFinal,
                              const std::function<void(const Proceso&)>& alTerminar) {
    std::unordered_map<int, ProcesoEnCaptura> activos;
    std::vector<Proceso> terminados;
    std::string linea;
    bool capturaCompleta = false;

    while (std::getline(entrada, linea)) {
        if (linea == "# fin-captura-ftrace") {
            capturaCompleta = true;
            break;
        }
        if (const auto pid = leerPidTerminado(linea)) {
            // Se marca el fin. El último sched_switch cierra el tramo pendiente.
            auto proceso = activos.find(*pid);
            if (proceso != activos.end()) {
                proceso->second.termino = true;
            }
            continue;
        }

        const auto cambio = leerCambioCPU(linea);
        if (!cambio) {
            continue;
        }

        auto anterior = activos.find(cambio->pidAnterior);
        if (anterior != activos.end()) {
            auto& registro = anterior->second;
            cerrarTramo(registro, cambio->marca);

            if (registro.termino || cambio->estadoAnterior.find_first_of("XxZ") != std::string::npos) {
                registro.proceso.finObservado = cambio->marca.instante;
                if (registro.proceso.rafaga > 0) {
                    terminados.push_back(std::move(registro.proceso));
                    if (alTerminar) {
                        alTerminar(terminados.back());
                    }
                }
                activos.erase(anterior);
            }
        }

        if (cambio->pidSiguiente != 0) {
            auto [posicion, primeraVez] = activos.try_emplace(cambio->pidSiguiente);
            auto& registro = posicion->second;
            if (primeraVez) {
                registro.proceso.pid = cambio->pidSiguiente;
                registro.proceso.nombre = cambio->nombreSiguiente;
                registro.proceso.prioridad = cambio->prioridadSiguiente;
            }
            registro.entrada = cambio->marca;
        }
    }

    if (entrada.bad()) {
        throw std::runtime_error("Error al leer la traza de Linux.");
    }
    if (exigirMarcaFinal && !capturaCompleta) {
        throw std::runtime_error("La captura se interrumpió antes de confirmar el final de la traza.");
    }
    prepararLlegadas(terminados);
    return terminados;
}
