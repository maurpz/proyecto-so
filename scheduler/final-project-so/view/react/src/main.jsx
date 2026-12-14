import React, { useRef, useState } from "react";
import { createRoot } from "react-dom/client";
import { Gantt, ms } from "./Gantt.jsx";
import { useCaptura } from "./useCaptura.js";
import "./estilos.css";

const estados = {
  esperando: "Esperando captura",
  capturando: "Captura en curso",
  finalizado: "Captura finalizada",
  error: "Captura interrumpida",
};

function Metricas({ datos }) {
  return <section aria-labelledby="titulo-espera">
    <h2 className="titulo-seccion" id="titulo-espera">Espera promedio</h2>
    <div className="promedios">
      {datos.resultados.map((resultado) => <article className="metrica" key={resultado.algoritmo}>
        <h3>{resultado.algoritmo}</h3>
        <strong>{ms(resultado.espera_promedio_us)} <small>ms</small></strong>
      </article>)}
    </div>
  </section>;
}

function TablaProcesos({ datos }) {
  const [algoritmo, cambiar] = useState("FCFS");
  const resultado = datos.resultados.find((r) => r.algoritmo === algoritmo) ?? datos.resultados[0];
  const metricas = new Map(resultado.procesos.map((p) => [p.pid, p]));
  return <section className="panel" aria-labelledby="titulo-procesos">
    <div className="panel-cabecera">
      <h2 id="titulo-procesos">Tiempos por proceso</h2>
      <label>Algoritmo <select value={resultado.algoritmo} onChange={(e) => cambiar(e.target.value)}>
        {datos.resultados.map((r) => <option key={r.algoritmo}>{r.algoritmo}</option>)}
      </select></label>
    </div>
    <div className="tabla">
      <table>
        <thead><tr>
          <th>Proceso</th><th>PID</th><th>Prioridad</th><th>Llegada (ms)</th>
          <th>Ráfaga (ms)</th><th>Espera (ms)</th><th>Respuesta (ms)</th><th>Retorno (ms)</th>
        </tr></thead>
        <tbody>{datos.procesos.map((p) => {
          const m = metricas.get(p.pid);
          return <tr key={p.pid}>
            <th scope="row">{p.nombre}</th><td>{p.pid}</td><td>{p.prioridad}</td>
            <td>{ms(p.llegada_us)}</td><td>{ms(p.rafaga_us)}</td><td>{ms(m.espera_us)}</td>
            <td>{ms(m.respuesta_us)}</td><td>{ms(m.retorno_us)}</td>
          </tr>;
        })}</tbody>
      </table>
    </div>
  </section>;
}

function App() {
  const { conexion, captura, ejemplo } = useCaptura();
  const [lectura, setLectura] = useState(null);
  const [error, setError] = useState("");
  const input = useRef(null);
  const datos = lectura?.datos ?? captura.datos ?? (captura.estado === "esperando" ? ejemplo : null);
  const fuente = lectura?.nombre ?? (captura.datos ? "Captura de Linux" : datos ? "Traza sintética de ejemplo" : "Linux · ftrace");
  const enVivo = captura.estado === "capturando";
  const estado = conexion !== "conectado" ? "Conectando al visor en vivo" : estados[captura.estado];

  async function abrir(evento) {
    const [archivo] = evento.target.files;
    evento.target.value = "";
    if (!archivo) return;
    try {
      const resultado = JSON.parse(await archivo.text());
      if (resultado.fuente !== "ftrace" || !resultado.procesos?.length ||
          resultado.resultados?.length !== 4) {
        throw new Error("Selecciona un JSON generado por el planificador de ftrace.");
      }
      setLectura({ nombre: archivo.name, datos: resultado });
      setError("");
    } catch (fallo) {
      setError(fallo.message);
    }
  }

  return <>
    <header className="cabecera">
      <div className="envoltura">
        <div className="barra-superior">
          <span className="marca"><i aria-hidden="true" />Sistemas Operativos</span>
          <div className="acciones">
            {lectura && <button className="secundario" type="button" onClick={() => setLectura(null)}>Volver al directo</button>}
            <button className="abrir" type="button" onClick={() => input.current.click()}>Abrir JSON <span aria-hidden="true">↗</span></button>
            <input ref={input} type="file" accept=".json,application/json" onChange={abrir} hidden />
          </div>
        </div>
        <div className="hero">
          <div><h1>Planificación de CPU</h1><p>Cuatro algoritmos sobre los procesos de Linux</p></div>
          <div className={`estado ${enVivo ? "activo" : ""}`} role="status">
            <i aria-hidden="true" />{estado}
          </div>
        </div>
      </div>
    </header>

    <main className="envoltura contenido">
      <div className="contexto">
        <span>{fuente}</span>
        {datos && <strong data-testid="cantidad-procesos">
          {datos.cantidad_procesos} {datos.cantidad_procesos === 1 ? "proceso" : "procesos"}
        </strong>}
      </div>
      {(error || captura.estado === "error") && <p className="aviso" role="alert">{error || captura.mensaje}</p>}
      {!lectura && captura.estado === "finalizado" && <p className="archivo">Resultado guardado en <code>{captura.mensaje}</code></p>}
      {datos ? <>
        <Metricas datos={datos} />
        <Gantt key={fuente} datos={datos} />
        <TablaProcesos datos={datos} />
      </> : <section className="panel espera">
        <h2>{enVivo ? "Esperando el primer proceso completo" : "Todavía no hay resultados"}</h2>
        <p>{enVivo
          ? "El recolector publica cada PID cuando observa su terminación."
          : "Inicia la captura de ftrace o abre un JSON guardado."}</p>
      </section>}
    </main>
  </>;
}

createRoot(document.getElementById("root")).render(<App />);
