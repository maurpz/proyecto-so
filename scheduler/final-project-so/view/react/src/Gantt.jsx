import React, { useState } from "react";

const colores = ["#489a85", "#6989c1", "#d9a350", "#a776a9", "#619ca7", "#cc8276"];
const formato = new Intl.NumberFormat("es-PE", { maximumFractionDigits: 4 });
export const ms = (tiempo) => formato.format(tiempo / 1000);

export function Gantt({ datos }) {
  const [seleccion, seleccionar] = useState(null);
  const fin = Math.max(1, ...datos.resultados.map((r) => r.tramos.at(-1)?.fin_us ?? 0));
  const procesos = new Map(datos.procesos.map((p, i) => [
    p.pid, { nombre: p.nombre, color: colores[i % colores.length] },
  ]));
  procesos.set(0, { nombre: "CPU ociosa", color: "#cdd8d9" });
  const incluyeOcio = datos.resultados.some((r) => r.tramos.some((tramo) => tramo.pid === 0));

  return <section className="panel gantt" aria-labelledby="titulo-gantt">
    <div className="panel-cabecera">
      <h2 id="titulo-gantt">Orden de atención</h2>
      <span className="nota">Tiempo del planificador</span>
    </div>
    <div className="leyenda" aria-label="Leyenda de procesos">
      {[...procesos].filter(([pid]) => pid !== 0 || incluyeOcio).map(([pid, proceso]) =>
        <span key={pid}><i style={{ background: proceso.color }} />{proceso.nombre}{pid ? ` · ${pid}` : ""}</span>
      )}
    </div>
    <div className="grafico">
      {datos.resultados.map((resultado) => <div className="fila-gantt" key={resultado.algoritmo}>
        <div className="nombre-algoritmo">{resultado.algoritmo}
          {resultado.quantum_us && <small>q = {ms(resultado.quantum_us)} ms</small>}
        </div>
        <div className="pista">
          {resultado.tramos.map((tramo, i) => {
            const proceso = procesos.get(tramo.pid);
            const porcentaje = 100 * (tramo.fin_us - tramo.inicio_us) / fin;
            const texto = `${resultado.algoritmo} · ${proceso.nombre} · ${ms(tramo.inicio_us)}–${ms(tramo.fin_us)} ms`;
            return <button key={i} className="tramo" type="button" title={texto} aria-label={texto}
              aria-pressed={seleccion === texto} onClick={() => seleccionar(texto)}
              style={{ left: `${100 * tramo.inicio_us / fin}%`, width: `${porcentaje}%`, background: proceso.color }}>
              {porcentaje >= 11 ? proceso.nombre : ""}
            </button>;
          })}
        </div>
      </div>)}
      <div className="fila-gantt escala">
        <span />
        <div className="eje">{[0, 1, 2, 3, 4].map((i) => <span key={i}>{ms(i * fin / 4)} ms</span>)}</div>
      </div>
    </div>
    <p className="detalle" aria-live="polite">{seleccion ?? "Selecciona un tramo para ver su intervalo."}</p>
  </section>;
}
