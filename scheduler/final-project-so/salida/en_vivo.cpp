#include "archivos_json.hpp"

#include <chrono>
#include <condition_variable>
#include <exception>
#include <iostream>
#include <mutex>
#include <thread>

void ejecutarEnVivo(std::istream& entrada, Tiempo quantum, const std::string& archivo) {
    guardarEstadoEnVivo("capturando", {}, quantum);

    std::mutex mutex;
    std::condition_variable cambio;
    std::vector<Proceso> nuevos;
    bool capturaTerminada = false;
    std::exception_ptr errorDePublicacion;

    // Agrupa las llegadas para actualizar la vista hasta cuatro veces por segundo.
    std::thread publicador([&] {
        try {
            std::vector<Proceso> acumulados;
            std::unique_lock<std::mutex> bloqueo(mutex);
            while (!cambio.wait_for(bloqueo, std::chrono::milliseconds(250),
                                    [&] { return capturaTerminada; })) {
                if (nuevos.empty()) {
                    continue;
                }
                std::vector<Proceso> lote;
                lote.swap(nuevos);
                bloqueo.unlock();

                for (auto& proceso : lote) {
                    acumulados.push_back(std::move(proceso));
                }
                prepararLlegadas(acumulados);
                guardarEstadoEnVivo("capturando", acumulados, quantum);

                bloqueo.lock();
            }
        } catch (...) {
            errorDePublicacion = std::current_exception();
        }
    });

    auto cerrarPublicador = [&] {
        {
            std::lock_guard<std::mutex> bloqueo(mutex);
            capturaTerminada = true;
        }
        cambio.notify_one();
        publicador.join();
    };

    try {
        const auto procesos = leerTraza(entrada, true, [&](const Proceso& terminado) {
            std::lock_guard<std::mutex> bloqueo(mutex);
            nuevos.push_back(terminado);
        });
        cerrarPublicador();

        guardarResultados(archivo, procesos, planificar(procesos, quantum), quantum);
        guardarEstadoEnVivo("finalizado", procesos, quantum, archivo);
        std::cout << "Guardado en " << archivo << '\n';

        if (errorDePublicacion) {
            std::cerr << "La vista perdió actualizaciones intermedias. Se guardó el resultado final.\n";
        }
    } catch (const std::exception& error) {
        if (publicador.joinable()) {
            cerrarPublicador();
        }
        try {
            guardarEstadoEnVivo("error", {}, quantum, error.what());
        } catch (...) {
            // El error original explica por qué se interrumpió la corrida.
        }
        throw;
    }
}
