import aedes from "aedes";
import { createServer } from "net";

const broker = aedes();
const server = createServer(broker.handle);
const port = Number(process.env.MQTT_PORT || 1883);

broker.on("client", (client) => {
  console.log(`[mqtt] client connected: ${client?.id || "anonymous"}`);
});

broker.on("publish", (packet, client) => {
  if (!client || !packet?.topic) {
    return;
  }
  console.log(`[mqtt] ${client.id} -> ${packet.topic}: ${packet.payload.toString()}`);
});

server.listen(port, "127.0.0.1", () => {
  console.log(`[mqtt] broker listening on mqtt://127.0.0.1:${port}`);
});
