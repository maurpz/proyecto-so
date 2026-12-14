# Planificación de CPU sobre capturas de Linux

Trabajo final de Sistemas Operativos, UNSA-EPCC. El programa toma una captura de **ftrace**, calcula la ráfaga de CPU por proceso y compara FCFS, Round Robin, Prioridad y HRRN sobre la misma entrada.

## 1. Compilar

Desde `final-project-so`, con Linux, un compilador C++17 y Make:

```sh
make
make probar  # Usa una traza sintética de prueba y requiere Python 3. No activa ftrace.
```

## 2. Capturar procesos reales con ftrace

Comprueba que `tracefs` esté montado y que el kernel exponga ambos eventos. Monta el sistema de archivos solo si todavía no aparece en `findmnt`.

```sh
findmnt -t tracefs
# Solo si no está montado:
sudo mount -t tracefs tracefs /sys/kernel/tracing

sudo test -r /sys/kernel/tracing/events/sched/sched_switch/format
sudo test -r /sys/kernel/tracing/events/sched/sched_process_exit/format
```

### Captura con el script

El script crea una instancia temporal, selecciona el reloj compartido `global`, activa los dos eventos durante la ventana indicada y guarda la traza de los procesos que Linux planificó en ese intervalo. Puedes abrir o ejecutar cualquier programa durante la ventana. La instancia temporal se elimina al cerrar la captura.

```sh
mkdir -p resultados
sudo ./captura/capturar-traza.sh 5 > resultados/linux.trace &&
    ./planificador traza resultados/linux.trace 6000 resultados/linux.json
```

Para comparar dos quantums con una única captura:

```sh
./planificador traza resultados/linux.trace 6000 resultados/q6.json 12000 resultados/q12.json
```

El valor del quantum se expresa en microsegundos. Si tracefs está montado en otra ruta, puedes indicar la ubicación con `sudo env TRACEFS=/sys/kernel/debug/tracing ./captura/capturar-traza.sh 5`.

### Activación manual con `trace_pipe`

Esta opción usa el mismo procedimiento de la versión anterior. La configuración se guarda antes de tocar la traza global y se restaura al terminar. Cambiar el reloj reinicia el búfer, y leer `trace_pipe` consume eventos. Si otra herramienta usa la instancia global, usa el script de arriba.

```bash
(
    set -e
    traza=/sys/kernel/tracing
    mkdir -p resultados
    sudo -v

    relojes=$(sudo cat "$traza/trace_clock")
    reloj_original=$(sed -n 's/.*\[\([^]]*\)\].*/\1/p' <<< "$relojes")
    cambio_original=$(sudo cat "$traza/events/sched/sched_switch/enable")
    salida_original=$(sudo cat "$traza/events/sched/sched_process_exit/enable")
    captura_original=$(sudo cat "$traza/tracing_on")
    test -n "$reloj_original"

    restaurar() {
        echo 0 | sudo tee "$traza/tracing_on" >/dev/null
        echo "$cambio_original" | sudo tee "$traza/events/sched/sched_switch/enable" >/dev/null
        echo "$salida_original" | sudo tee "$traza/events/sched/sched_process_exit/enable" >/dev/null
        echo "$reloj_original" | sudo tee "$traza/trace_clock" >/dev/null
        echo "$captura_original" | sudo tee "$traza/tracing_on" >/dev/null
    }
    trap restaurar EXIT
    trap 'exit 130' INT
    trap 'exit 143' TERM

    echo 0 | sudo tee "$traza/tracing_on" >/dev/null
    echo global | sudo tee "$traza/trace_clock" >/dev/null
    echo 1 | sudo tee "$traza/events/sched/sched_switch/enable" >/dev/null
    echo 1 | sudo tee "$traza/events/sched/sched_process_exit/enable" >/dev/null
    echo 1 | sudo tee "$traza/tracing_on" >/dev/null

    estado=0
    sudo timeout 5s cat "$traza/trace_pipe" > resultados/manual.trace || estado=$?
    # 124 significa que la ventana de timeout se completó.
    [[ $estado == 0 || $estado == 124 ]]
) && ./planificador traza resultados/manual.trace 6000 resultados/manual.json
```

También puedes pasar una traza por entrada estándar con `./planificador traza - 6000 resultados/linux.json < resultados/linux.trace`.

## 3. Ver la captura en vivo

Para la vista se necesita Node.js y pnpm. Desde `final-project-so`, abre el visor React en una terminal:

```sh
pnpm --dir view/react install --frozen-lockfile
pnpm --dir view/react dev
```

Entra a [http://127.0.0.1:5173](http://127.0.0.1:5173/). En otra terminal, inicia la captura de ftrace. El script usa `sudo` solo para leer ftrace y configurar su instancia temporal:

```sh
# Ventana de 15 segundos, quantum de 6000 µs, ruta del resultado final.
./captura/en-vivo.sh 15 6000 resultados/linux.json
```

Durante la ventana puedes abrir y cerrar programas o ejecutar comandos. Cuando Linux reporta el fin de un PID, el recolector ya conoce su ráfaga observada y lo incorpora al Gantt y a las estadísticas. La vista recibe actualizaciones por eventos del servidor y las agrupa varias veces por segundo. Los tramos de los algoritmos se calculan sobre todos los procesos disponibles hasta ese momento.

Al finalizar, el JSON se guarda en `resultados/linux.json` con el mismo formato que la ejecución por archivo. El visor usa un estado intermedio en `resultados/.estado-en-vivo.json`. Una captura interrumpida se muestra como error y deja intacto el JSON final anterior. Para revisar una corrida guardada, pulsa **Abrir JSON**. Puedes volver al directo desde el mismo visor.

Para compilar y servir la versión de producción local:

```sh
pnpm --dir view/react build
pnpm --dir view/react preview
```

Cuando todavía no hay una corrida, la página muestra una **traza sintética de ejemplo**. Pulsa un tramo para ver inicio, fin y duración y cambia el algoritmo de la tabla para comparar sus métricas por PID.

## 4. Dónde está cada parte

| Carpeta o archivo | Qué contiene |
| --- | --- |
| [captura/](captura/) | `capturar-traza.sh` configura ftrace y `en-vivo.sh` abre el flujo continuo. En [`recolector.cpp`](captura/recolector.cpp), empieza por `leerTraza`: cierra tramos, suma CPU y entrega los procesos que terminan. |
| [algoritmos/](algoritmos/) | Un archivo por algoritmo: [FCFS](algoritmos/fcfs.cpp), [Round Robin](algoritmos/round_robin.cpp), [Prioridad](algoritmos/prioridad.cpp) y [HRRN](algoritmos/hrrn.cpp). |
| [salida/](salida/) | Calcula métricas por PID, publica los resultados parciales y escribe el JSON final. |
| [view/react/](view/react/) | Vista React con las actualizaciones en vivo, el Gantt y la tabla de tiempos. |
| [pruebas/](pruebas/) | Traza sintética y comprobaciones de captura, cola y métricas. |
| [entrega/](entrega/) | Informe, presentación, anexo y resultados de prueba. |
| `main.cpp` y `modelo.hpp` | Punto de entrada y tipos compartidos. |

### Llegadas y métricas

El recolector observa cuánto tiempo duró cada tramo de CPU y los suma por PID. Usa la prioridad del primer ingreso observado. Solo envía a los algoritmos los PID que tienen tiempo medido y cuyo término se observó dentro de la ventana.

La llegada de un trabajo es su terminación observada menos la primera terminación observada. Los cuatro algoritmos reciben esa misma lista ordenada. En caso de empate de llegada, se ordena por PID. Cada política calcula el orden de atención para el modelo de una CPU.

- **Retorno** = fin del último tramo planificado − llegada.
- **Respuesta** = inicio del primer tramo planificado − llegada.
- **Espera** = retorno − ráfaga. Incluye la espera entre turnos de Round Robin.
- **Espera promedio** = suma de las esperas ÷ cantidad de procesos.

El JSON incluye los tramos observados en Linux y los tramos decididos por cada algoritmo. Guarda tiempos en microsegundos. La vista muestra milisegundos.

Referencias: [ftrace en Linux](https://www.kernel.org/doc/html/latest/trace/ftrace.html), [eventos sched del kernel](https://github.com/torvalds/linux/blob/master/include/trace/events/sched.h), [algoritmos de planificación, UC Davis](https://nob.cs.ucdavis.edu/classes/ecs150-2022-02/handouts/sched1.html).
