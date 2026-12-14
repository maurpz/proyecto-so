import { readFileSync, watchFile, unwatchFile } from "node:fs";
import { fileURLToPath } from "node:url";
import { defineConfig } from "vite";

const estado = process.env.CAPTURA_ESTADO ??
  fileURLToPath(new URL("../../resultados/.estado-en-vivo.json", import.meta.url));

function leerEstado() {
  try {
    return JSON.parse(readFileSync(estado, "utf8"));
  } catch (error) {
    if (error.code === "ENOENT") {
      return { estado: "esperando", datos: null };
    }
    return { estado: "error", mensaje: "No se pudo leer el estado de la captura.", datos: null };
  }
}

function configurarEventos(servidor) {
  const clientes = new Set();
  const enviar = (respuesta, datos) => respuesta.write(`data: ${JSON.stringify(datos)}\n\n`);
  const publicar = () => {
    if (!clientes.size) return;
    const datos = leerEstado();
    for (const respuesta of clientes) enviar(respuesta, datos);
  };

  watchFile(estado, { interval: 200, persistent: false }, publicar);
  const heartbeat = setInterval(() => {
    for (const respuesta of clientes) respuesta.write(": conectado\n\n");
  }, 15_000);
  heartbeat.unref();

  servidor.middlewares.use("/api/captura", (solicitud, respuesta) => {
    if (solicitud.method !== "GET") {
      respuesta.writeHead(405, { Allow: "GET" }).end();
      return;
    }

    respuesta.writeHead(200, {
      "Content-Type": "text/event-stream; charset=utf-8",
      "Cache-Control": "no-cache",
      Connection: "keep-alive",
    });
    clientes.add(respuesta);
    enviar(respuesta, leerEstado());
    respuesta.on("close", () => clientes.delete(respuesta));
  });

  servidor.httpServer?.once("close", () => {
    unwatchFile(estado, publicar);
    clearInterval(heartbeat);
  });
}

export default defineConfig({
  plugins: [{
    name: "captura-en-vivo",
    configureServer: configurarEventos,
    configurePreviewServer: configurarEventos,
  }],
});
