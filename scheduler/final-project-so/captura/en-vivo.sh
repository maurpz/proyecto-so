#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

segundos=${1:-15}
quantum=${2:-6000}
archivo=${3:-resultados/linux.json}
make
mkdir -p resultados
sudo -v

(
    flock -n 9 || { echo 'Ya hay una captura en vivo.' >&2; exit 1; }
    sudo ./captura/capturar-traza.sh --vivo "$segundos" |
        ./planificador vivo - "$quantum" "$archivo"
) 9>resultados/.captura-en-vivo.lock
