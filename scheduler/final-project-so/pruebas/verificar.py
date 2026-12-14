import json
import subprocess
import tempfile
import time
from pathlib import Path


def ejecutar(*argumentos, salida):
    subprocess.run(["./planificador", *argumentos, salida], check=True)
    return json.loads(salida.read_text())


def tramos(resultado):
    return [(t["pid"], t["inicio_us"], t["fin_us"]) for t in resultado["tramos"]]


def verificar_metricas(corrida):
    assert corrida["cantidad_procesos"] == len(corrida["procesos"])
    for resultado in corrida["resultados"]:
        ultimo_fin = 0
        por_pid = {}
        for pid, inicio, fin in tramos(resultado):
            assert inicio == ultimo_fin and fin > inicio
            ultimo_fin = fin
            por_pid.setdefault(pid, []).append((inicio, fin))
        for proceso, metrica in zip(corrida["procesos"], resultado["procesos"], strict=True):
            assert proceso["pid"] == metrica["pid"]
            intervalos = por_pid[proceso["pid"]]
            rafaga = sum(fin - inicio for inicio, fin in intervalos)
            assert rafaga == proceso["rafaga_us"] > 0
            llegada = proceso["llegada_us"]
            origen = corrida["procesos"][0]["fin_observado_us"]
            assert llegada == proceso["fin_observado_us"] - origen
            assert metrica["retorno_us"] == intervalos[-1][1] - llegada
            assert metrica["respuesta_us"] == intervalos[0][0] - llegada >= 0
            assert metrica["espera_us"] == metrica["retorno_us"] - rafaga >= 0
        promedio = sum(m["espera_us"] for m in resultado["procesos"]) / corrida["cantidad_procesos"]
        assert abs(promedio - resultado["espera_promedio_us"]) <= 0.00051


with tempfile.TemporaryDirectory() as directorio:
    salida = Path(directorio) / "resultado.json"
    ronda = ejecutar("traza", "pruebas/cambios.trace", "3", salida=salida)
    procesos = ronda["procesos"]
    assert [p["llegada_us"] for p in procesos] == [0, 2, 3, 19]
    assert [p["rafaga_us"] for p in procesos] == [10, 3, 4, 3]
    assert procesos[0]["nombre"] == "carga larga"
    assert [p["prioridad"] for p in procesos] == [125, 120, 110, 120]
    assert len(procesos[0]["intervalos_cpu"]) == 2
    fcfs, rr, prioridad, hrrn = ronda["resultados"]
    assert tramos(fcfs) == [(101, 0, 10), (102, 10, 13), (103, 13, 17),
                           (0, 17, 19), (104, 19, 22)]
    assert tramos(rr) == [(101, 0, 3), (102, 3, 6), (103, 6, 9), (101, 9, 12),
                         (103, 12, 13), (101, 13, 16), (101, 16, 17),
                         (0, 17, 19), (104, 19, 22)]
    assert [t[0] for t in tramos(prioridad)] == [101, 103, 102, 0, 104]
    assert tramos(hrrn) == tramos(fcfs)
    assert [r["espera_promedio_us"] for r in ronda["resultados"]] == [4.5, 3.5, 4.75, 4.5]
    verificar_metricas(ronda)

    variante = Path(directorio) / "variante.trace"
    traza = Path("pruebas/cambios.trace").read_text()
    variante.write_text(traza.replace("[001] d..2  100.000010", "[001] d..2  100.000005"))
    ronda_hrrn = ejecutar("traza", variante, "3", salida=salida)
    assert [t[0] for t in tramos(ronda_hrrn["resultados"][0])][:3] == [101, 102, 103]
    assert [t[0] for t in tramos(ronda_hrrn["resultados"][3])][:3] == [101, 103, 102]
    verificar_metricas(ronda_hrrn)

    segunda_salida = Path(directorio) / "quantum-6.json"
    subprocess.run(["./planificador", "traza", "-", "3", salida, "6", segunda_salida],
                   input=traza, text=True, check=True)
    assert json.loads(salida.read_text()) == ronda
    quantum_6 = json.loads(segunda_salida.read_text())
    assert quantum_6["fuente"] == "ftrace" and quantum_6["procesos"] == procesos
    assert quantum_6["resultados"][1]["quantum_us"] == 6
    assert tramos(quantum_6["resultados"][1]) != tramos(rr)
    verificar_metricas(quantum_6)

    # Mantener la entrada abierta para comprobar que se publica antes del cierre.
    ejecutable = Path("planificador").resolve()
    carpeta = Path(directorio)
    estado = carpeta / "resultados/.estado-en-vivo.json"
    final = carpeta / "vivo.json"
    with subprocess.Popen([ejecutable, "vivo", "-", "3", final], cwd=carpeta,
                          stdin=subprocess.PIPE, text=True) as vivo:
        try:
            vivo.stdin.write("\n".join(traza.splitlines()[:8]) + "\n")
            vivo.stdin.flush()
            limite = time.monotonic() + 5
            while time.monotonic() < limite:
                if estado.exists():
                    actual = json.loads(estado.read_text())
                    if actual.get("datos"):
                        break
                time.sleep(0.02)
            else:
                raise AssertionError("No se publicó la primera llegada en vivo")
            assert actual["estado"] == "capturando" and actual["datos"]["cantidad_procesos"] == 1
            assert not final.exists()
            vivo.stdin.write("\n".join(traza.splitlines()[8:]) + "\n# fin-captura-ftrace\n")
            vivo.stdin.close()
            assert vivo.wait(timeout=5) == 0
        finally:
            if vivo.poll() is None:
                vivo.kill()

    assert json.loads(final.read_text()) == ronda
    assert json.loads(estado.read_text())["estado"] == "finalizado"

    incompleto = subprocess.run([ejecutable, "vivo", "-", "3", final], cwd=carpeta,
                                input=traza, text=True, capture_output=True)
    assert incompleto.returncode != 0 and json.loads(estado.read_text())["estado"] == "error"
    assert json.loads(final.read_text()) == ronda

print("Traza por archivo y stdin, emisión en vivo y JSON final verificados.")
