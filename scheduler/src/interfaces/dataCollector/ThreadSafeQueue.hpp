#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <chrono>
#include <utility>
#include <stdexcept>

template<typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;

    mutable std::mutex mutex;

    std::condition_variable condition;

    bool closed = false;

public:

    // 01. Insertar elemento.
    void push(T item) {
        {
            std::lock_guard<std::mutex> lock(mutex);

            if (closed) {
                throw std::logic_error("Queue is closed");
            }

            queue.push(std::move(item));
        }

        condition.notify_one();
    }

    // 02. Retirar elemento sin esperar.
    std::optional<T> tryPop() {
        std::lock_guard<std::mutex> lock(mutex);

        if (queue.empty()) {
            return std::nullopt;
        }

        T item = std::move(queue.front());

        queue.pop();

        return item;
    }

    // 03. Esperar y retirar elemento.
    std::optional<T> waitAndPop(
        std::chrono::microseconds timeout
    ) {
        std::unique_lock<std::mutex> lock(mutex);

        condition.wait_for(
            lock,
            timeout,
            [this]() {
                return !queue.empty() || closed;
            }
        );

        if (queue.empty()) {
            return std::nullopt;
        }

        T item = std::move(queue.front());

        queue.pop();

        return item;
    }

    // 04. Verificar si está vacía.
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);

        return queue.empty();
    }

    // 05. Cerrar la cola.
    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex);

            closed = true;
        }

        condition.notify_all();
    }
};