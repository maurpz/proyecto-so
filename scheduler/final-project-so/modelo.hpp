#pragma once

#include <cstdint>
#include <functional>
#include <istream>
#include <string>
#include <vector>

using Tiempo = std::int64_t; // Todos los tiempos se expresan en microsegundos.

struct IntervaloCPU {
    int cpu;
    Tiempo inicio;
    Tiempo fin;
};

struct Proceso {
    int pid;
    std::string nombre;
    int prioridad;
    Tiempo finObservado = 0;
    Tiempo rafaga = 0;
    Tiempo llegada = 0;
    std::vector<IntervaloCPU> intervalos;
};

struct Tramo {
    int pid; // 0 representa CPU ociosa.
    Tiempo inicio;
    Tiempo fin;
};

struct Resultado {
    std::string algoritmo;
    std::vector<Tramo> tramos;
};

std::vector<Proceso> leerTraza(std::istream& entrada, bool exigirMarcaFinal = false,
                              const std::function<void(const Proceso&)>& alTerminar = {});
void prepararLlegadas(std::vector<Proceso>& procesos);
std::vector<Resultado> planificar(const std::vector<Proceso>& procesos, Tiempo quantum);
void guardarResultados(const std::string& archivo, const std::vector<Proceso>& procesos,
                       const std::vector<Resultado>& resultados, Tiempo quantum);
void ejecutarEnVivo(std::istream& entrada, Tiempo quantum, const std::string& archivo);
