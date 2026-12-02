#include "DataCollector.hpp"
#include <stdexcept>
#include <utility>

DataCollector::DataCollector(
    ThreadSafeQueue<CapturedProcess>& outputQueue
) : outputQueue(outputQueue) {}

void DataCollector::run() {

    if (running.exchange(true)) {
        throw std::logic_error(
            "Collector is already running"
        );
    }

    try {
        if (!reader.open("/sys/kernel/tracing/trace_pipe")) {
            throw std::runtime_error(
                "Could not open trace_pipe"
            );
        }

        std::string line;

        while (running && reader.readLine(line)) {

            if (!running) {
                break;
            }

            // 01. Interpretar evento.
            auto event = parser.parseEvent(line);

            if (!event.has_value()) {
                continue;
            }

            // 02. Actualizar seguimiento.
            auto process = tracker.track(event.value());

            if (!process.has_value()) {
                continue;
            }

            // 03. Construir proceso capturado.
            CapturedProcess capturedProcess;

            capturedProcess.process =
                std::move(process.value());

            capturedProcess.capturedAt =
                std::chrono::steady_clock::now();

            // 04. Entregar proceso al consumidor.
            outputQueue.push(std::move(capturedProcess));
        }

        reader.close();
        running = false;

    } catch (...) {
        reader.close();
        running = false;
        throw;
    }
}

void DataCollector::stop() {
    running = false;
}

bool DataCollector::isRunning() const {
    return running.load();
}