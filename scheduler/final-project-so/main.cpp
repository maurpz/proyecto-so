#include "modelo.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {

Tiempo leerQuantum(const std::string& texto) {
    std::size_t leidos = 0;
    const Tiempo quantum = std::stoll(texto, &leidos);
    if (leidos != texto.size() || quantum < 1 || quantum > 1'000'000'000) {
        throw std::runtime_error("Quantum fuera de rango: " + texto);
    }
    return quantum;
}

std::vector<Proceso> cargarProcesos(const std::string& ruta) {
    if (ruta == "-") {
        return leerTraza(std::cin);
    }

    std::ifstream entrada(ruta);
    if (!entrada) {
        throw std::runtime_error("No se pudo abrir la traza: " + ruta);
    }
    return leerTraza(entrada);
}

void ejecutar(const std::vector<Proceso>& procesos, Tiempo quantum, const std::string& salida) {
    const auto resultados = planificar(procesos, quantum);
    guardarResultados(salida, procesos, resultados, quantum);
    std::cout << "Guardado en " << salida << '\n';
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string modo = argc > 1 ? argv[1] : "";
    const bool vivo = modo == "vivo" && argc == 5 && std::string(argv[2]) == "-";
    const bool archivo = modo == "traza" && (argc == 5 || argc == 7);
    if (!vivo && !archivo) {
        std::cerr << "Uso: ./planificador traza ARCHIVO_O_- QUANTUM_US SALIDA_JSON"
                     " [QUANTUM_2_US SALIDA_2]\n"
                     "     ./planificador vivo - QUANTUM_US SALIDA_JSON\n";
        return 1;
    }

    try {
        const Tiempo quantum = leerQuantum(argv[3]);
        if (vivo) {
            ejecutarEnVivo(std::cin, quantum, argv[4]);
            return 0;
        }
        const Tiempo segundoQuantum = argc == 7 ? leerQuantum(argv[5]) : 0;
        const auto procesos = cargarProcesos(argv[2]);

        std::cout << "Fuente: ftrace · " << procesos.size() << " procesos\n";
        ejecutar(procesos, quantum, argv[4]);
        if (segundoQuantum > 0) {
            ejecutar(procesos, segundoQuantum, argv[6]);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
