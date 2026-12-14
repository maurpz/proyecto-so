#include "archivos_json.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>

#include <unistd.h>

namespace {

void cadena(std::ostream& salida, const std::string& texto) {
    static const std::string hex = "0123456789abcdef";
    salida << '"';
    for (const unsigned char c : texto) {
        if (c == '"' || c == '\\') {
            salida << '\\' << c;
        } else if (c < 32) {
            salida << "\\u00" << hex[c >> 4] << hex[c & 15];
        } else {
            salida << c;
        }
    }
    salida << '"';
}

void escribirCaptura(std::ostream& salida, const std::vector<Proceso>& procesos) {
    salida << "{\n  \"fuente\": \"ftrace\",\n  \"unidad\": \"us\",\n  \"cantidad_procesos\": "
           << procesos.size()
           << ",\n  \"procesos\": [";
    const char* separador = "";
    for (const auto& proceso : procesos) {
        salida << separador << "\n    {\"pid\":" << proceso.pid << ",\"nombre\":";
        cadena(salida, proceso.nombre);
        salida << ",\"prioridad\":" << proceso.prioridad
               << ",\"fin_observado_us\":" << proceso.finObservado
               << ",\"llegada_us\":" << proceso.llegada << ",\"rafaga_us\":" << proceso.rafaga
               << ",\"intervalos_cpu\":[";
        const char* separadorIntervalos = "";
        for (const auto& intervalo : proceso.intervalos) {
            salida << separadorIntervalos << "{\"cpu\":" << intervalo.cpu
                   << ",\"inicio_us\":" << intervalo.inicio << ",\"fin_us\":" << intervalo.fin << '}';
            separadorIntervalos = ",";
        }
        salida << "]}";
        separador = ",";
    }
    salida << "\n  ]";
}

double escribirResultado(std::ostream& salida, const Resultado& resultado,
                         const std::vector<Proceso>& procesos, Tiempo quantum) {
    salida << "\n    {\"algoritmo\":";
    cadena(salida, resultado.algoritmo);
    if (resultado.algoritmo == "Round Robin") {
        salida << ",\"quantum_us\":" << quantum;
    }
    salida << ",\n      \"tramos\":[";

    std::unordered_map<int, Tiempo> primerInicio;
    std::unordered_map<int, Tiempo> ultimoFin;
    const char* separador = "";
    for (const auto& tramo : resultado.tramos) {
        salida << separador << "{\"pid\":" << tramo.pid << ",\"inicio_us\":" << tramo.inicio
               << ",\"fin_us\":" << tramo.fin << '}';
        separador = ",";
        if (tramo.pid != 0) {
            primerInicio.try_emplace(tramo.pid, tramo.inicio);
            ultimoFin[tramo.pid] = tramo.fin;
        }
    }

    salida << "],\n      \"procesos\":[";
    separador = "";
    double sumaEspera = 0;
    for (const auto& proceso : procesos) {
        const Tiempo retorno = ultimoFin.at(proceso.pid) - proceso.llegada;
        const Tiempo espera = retorno - proceso.rafaga;
        const Tiempo respuesta = primerInicio.at(proceso.pid) - proceso.llegada;
        sumaEspera += espera;
        salida << separador << "{\"pid\":" << proceso.pid << ",\"espera_us\":" << espera
               << ",\"respuesta_us\":" << respuesta << ",\"retorno_us\":" << retorno << '}';
        separador = ",";
    }

    const double promedio = sumaEspera / procesos.size();
    salida << "],\n      \"espera_promedio_us\":" << std::fixed << std::setprecision(3) << promedio
           << '}';
    return promedio;
}

void escribirResultados(std::ostream& salida, const std::vector<Proceso>& procesos,
                        const std::vector<Resultado>& resultados, Tiempo quantum, bool mostrar) {
    escribirCaptura(salida, procesos);
    salida << ",\n  \"resultados\": [";
    const char* separador = "";
    for (const auto& resultado : resultados) {
        salida << separador;
        const double promedio = escribirResultado(salida, resultado, procesos, quantum);
        if (mostrar) {
            std::cout << resultado.algoritmo << " · espera promedio: " << std::fixed
                      << std::setprecision(3) << promedio << " µs\n";
        }
        separador = ",";
    }
    salida << "\n  ]\n}";
}

void guardarArchivo(const std::string& archivo, const std::function<void(std::ostream&)>& escribir) {
    const std::filesystem::path ruta(archivo);
    if (ruta.has_parent_path()) {
        std::filesystem::create_directories(ruta.parent_path());
    }
    const auto temporal = ruta.string() + "." + std::to_string(getpid()) + ".tmp";

    try {
        std::ofstream salida(temporal);
        salida.exceptions(std::ios::failbit | std::ios::badbit);
        escribir(salida);
        salida << '\n';
        salida.close();
        std::filesystem::rename(temporal, ruta);
    } catch (...) {
        std::error_code error;
        std::filesystem::remove(temporal, error);
        throw;
    }
}

} // namespace

void guardarResultados(const std::string& archivo, const std::vector<Proceso>& procesos,
                       const std::vector<Resultado>& resultados, Tiempo quantum) {
    guardarArchivo(archivo, [&](std::ostream& salida) {
        escribirResultados(salida, procesos, resultados, quantum, true);
    });
}

void guardarEstadoEnVivo(const std::string& estado, const std::vector<Proceso>& procesos,
                        Tiempo quantum, const std::string& mensaje) {
    guardarArchivo("resultados/.estado-en-vivo.json", [&](std::ostream& salida) {
        salida << "{\"estado\":";
        cadena(salida, estado);
        salida << ",\"mensaje\":";
        cadena(salida, mensaje);
        salida << ",\"datos\":";
        if (procesos.empty()) {
            salida << "null";
        } else {
            escribirResultados(salida, procesos, planificar(procesos, quantum), quantum, false);
        }
        salida << '}';
    });
}
