#!/usr/bin/env bash
# Captura procesos reales durante una ventana. La traza se escribe en stdout.
set -euo pipefail

vivo=false
if [[ ${1:-} == --vivo ]]; then
    vivo=true
    shift
fi
segundos=${1:-5}
if [[ ! $segundos =~ ^([1-9]|[1-5][0-9]|60)$ || $# -gt 1 ]]; then
    echo "Uso: sudo $0 [--vivo] [segundos, de 1 a 60]" >&2
    exit 1
fi

raiz=${TRACEFS:-/sys/kernel/tracing}
if [[ ! -d "$raiz/instances" ]]; then
    echo "No se pudo acceder a $raiz/instances. Revisa el montaje y ejecuta con sudo." >&2
    exit 1
fi

instancia="$raiz/instances/final-project-so-$$"
mkdir -- "$instancia"
trap 'rmdir -- "$instancia"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

echo 0 > "$instancia/tracing_on"
echo global > "$instancia/trace_clock"
echo 1 > "$instancia/events/sched/sched_switch/enable"
echo 1 > "$instancia/events/sched/sched_process_exit/enable"

echo 1 > "$instancia/tracing_on"
if "$vivo"; then
    estado=0
    timeout "$segundos" cat "$instancia/trace_pipe" || estado=$?
    [[ $estado == 0 || $estado == 124 ]] || exit "$estado"
else
    sleep "$segundos"
fi
echo 0 > "$instancia/tracing_on"

if ! awk '/^(overrun|commit overrun|dropped events):/ && $NF + 0 > 0 { fallo = 1 }
          END { exit fallo }' "$instancia"/per_cpu/cpu*/stats; then
    echo 'La traza perdió eventos o no se pudo comprobar el búfer. Prueba una ventana más corta.' >&2
    exit 1
fi

if "$vivo"; then
    printf '\n# fin-captura-ftrace\n'
else
    cat -- "$instancia/trace"
fi
