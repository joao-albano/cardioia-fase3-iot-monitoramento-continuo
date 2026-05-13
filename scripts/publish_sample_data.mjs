import mqtt from "mqtt";

const topic = "cardioia/paciente001/vitals";
const brokerUrl = process.env.MQTT_URL || "mqtt://127.0.0.1:1883";
const samplesToSend = Number(process.env.SAMPLES || 6);
const intervalMs = Number(process.env.INTERVAL_MS || 1500);

function buildSample(index) {
  const temperature = Number((36.4 + (index % 4) * 0.7).toFixed(1));
  const bpm = 72 + index * 12;
  const alerts = [];

  if (temperature > 38.0) {
    alerts.push("high_temperature");
  }
  if (bpm > 120) {
    alerts.push("high_bpm");
  }
  if (bpm < 50) {
    alerts.push("low_bpm");
  }

  return {
    patient_id: "paciente001",
    timestamp: new Date().toISOString(),
    temperature_c: temperature,
    humidity_pct: 50 + index,
    bpm,
    alerts
  };
}

const client = mqtt.connect(brokerUrl, { clientId: "cardioia-local-publisher" });

client.on("connect", () => {
  console.log(`[publisher] connected to ${brokerUrl}`);

  let sent = 0;
  const timer = setInterval(() => {
    if (sent >= samplesToSend) {
      clearInterval(timer);
      client.end(true, () => {
        console.log("[publisher] finished");
        process.exit(0);
      });
      return;
    }

    const payload = buildSample(sent);
    client.publish(topic, JSON.stringify(payload));
    console.log(`[publisher] published sample ${sent + 1}/${samplesToSend}`);
    sent += 1;
  }, intervalMs);
});

client.on("error", (error) => {
  console.error("[publisher] error:", error.message);
  process.exit(1);
});
