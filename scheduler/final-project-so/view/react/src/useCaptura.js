import { useEffect, useState } from "react";

export function useCaptura() {
  const [conexion, setConexion] = useState("conectando");
  const [captura, setCaptura] = useState({ estado: "esperando", datos: null });
  const [ejemplo, setEjemplo] = useState(null);

  useEffect(() => {
    const controlador = new AbortController();
    fetch("/ejemplo.json", { signal: controlador.signal })
      .then((respuesta) => respuesta.ok ? respuesta.json() : null)
      .then(setEjemplo)
      .catch(() => {});

    const eventos = new EventSource("/api/captura");
    eventos.onopen = () => setConexion("conectado");
    eventos.onerror = () => setConexion("reconectando");
    eventos.onmessage = ({ data }) => {
      const actualizacion = JSON.parse(data);
      setCaptura((anterior) => ({
        ...actualizacion,
        datos: actualizacion.estado === "error" ? anterior.datos : actualizacion.datos,
      }));
    };

    return () => {
      eventos.close();
      controlador.abort();
    };
  }, []);

  return { conexion, captura, ejemplo };
}
