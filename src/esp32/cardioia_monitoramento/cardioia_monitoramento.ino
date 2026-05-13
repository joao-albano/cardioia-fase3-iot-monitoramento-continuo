#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

// CardioIA - Fase 3
// Sketch de referência para Wokwi com lógica de Edge Computing,
// fila offline limitada, sincronização posterior e publicação MQTT.

#define DHT_PIN 15
#define DHT_TYPE DHT22
#define BUTTON_PIN 4
#define LED_PIN 2

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Modo 1 - demonstracao publica com broker aberto.
// Esse modo costuma ser o mais simples para o Wokwi.
const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;

// Modo 2 - HiveMQ Cloud.
// Se quiser usar broker autenticado, substitua os valores acima
// pelo endpoint e porta da sua instancia cloud e habilite usuario/senha abaixo.
const bool MQTT_USE_AUTH = false;
const char* MQTT_USERNAME = "";
const char* MQTT_PASSWORD = "";

const char* MQTT_TOPIC = "cardioia/paciente001/vitals";
const char* PATIENT_ID = "paciente001";

const unsigned long SENSOR_INTERVAL_MS = 5000;
const unsigned long BPM_WINDOW_MS = 15000;
const size_t MAX_PENDING_SAMPLES = 10;

struct VitalSample {
  String patientId;
  String timestamp;
  float temperatureC;
  float humidityPct;
  int bpm;
  String alerts;
};

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

VitalSample pendingSamples[MAX_PENDING_SAMPLES];
size_t pendingCount = 0;

bool wifiConnected = true;
bool lastButtonState = HIGH;
unsigned long pulseCount = 0;
unsigned long lastSensorRead = 0;
unsigned long bpmWindowStart = 0;

String isoTimestamp() {
  unsigned long seconds = millis() / 1000;
  return "T+" + String(seconds) + "s";
}

String buildAlerts(float temperatureC, int bpm) {
  String alerts = "";

  if (temperatureC > 38.0) {
    alerts += "high_temperature";
  }
  if (bpm > 120) {
    if (!alerts.isEmpty()) {
      alerts += ",";
    }
    alerts += "high_bpm";
  }
  if (bpm < 50) {
    if (!alerts.isEmpty()) {
      alerts += ",";
    }
    alerts += "low_bpm";
  }

  return alerts;
}

void enqueueSample(const VitalSample& sample) {
  if (pendingCount < MAX_PENDING_SAMPLES) {
    pendingSamples[pendingCount++] = sample;
    return;
  }

  // Mantém a coleta removendo a amostra mais antiga quando a fila lota.
  for (size_t index = 1; index < MAX_PENDING_SAMPLES; index++) {
    pendingSamples[index - 1] = pendingSamples[index];
  }
  pendingSamples[MAX_PENDING_SAMPLES - 1] = sample;
}

String toJson(const VitalSample& sample) {
  StaticJsonDocument<256> doc;
  JsonArray alerts = doc.createNestedArray("alerts");

  doc["patient_id"] = sample.patientId;
  doc["timestamp"] = sample.timestamp;
  doc["temperature_c"] = sample.temperatureC;
  doc["humidity_pct"] = sample.humidityPct;
  doc["bpm"] = sample.bpm;

  if (sample.alerts.length() > 0) {
    int start = 0;
    while (true) {
      int delimiter = sample.alerts.indexOf(',', start);
      if (delimiter == -1) {
        alerts.add(sample.alerts.substring(start));
        break;
      }
      alerts.add(sample.alerts.substring(start, delimiter));
      start = delimiter + 1;
    }
  }

  String payload;
  serializeJson(doc, payload);
  return payload;
}

bool publishSample(const VitalSample& sample) {
  String payload = toJson(sample);
  Serial.println(payload);

  if (!mqttClient.connected()) {
    return false;
  }

  return mqttClient.publish(MQTT_TOPIC, payload.c_str());
}

void flushPendingSamples() {
  if (!wifiConnected || !mqttClient.connected() || pendingCount == 0) {
    return;
  }

  for (size_t index = 0; index < pendingCount; index++) {
    publishSample(pendingSamples[index]);
  }

  pendingCount = 0;
}

int calculateBpm() {
  unsigned long now = millis();
  if (bpmWindowStart == 0) {
    bpmWindowStart = now;
  }

  unsigned long elapsed = now - bpmWindowStart;
  if (elapsed < BPM_WINDOW_MS) {
    return pulseCount * (60000 / BPM_WINDOW_MS);
  }

  int bpm = pulseCount * (60000 / BPM_WINDOW_MS);
  pulseCount = 0;
  bpmWindowStart = now;
  return bpm;
}

void maintainConnections() {
  if (!wifiConnected) {
    WiFi.disconnect(true);
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }

  if (!mqttClient.connected()) {
    if (MQTT_USE_AUTH) {
      mqttClient.connect("cardioia-fase3-simulator", MQTT_USERNAME, MQTT_PASSWORD);
    } else {
      mqttClient.connect("cardioia-fase3-simulator");
    }
  }
}

void capturePulse() {
  bool currentState = digitalRead(BUTTON_PIN);
  if (lastButtonState == HIGH && currentState == LOW) {
    pulseCount++;
  }
  lastButtonState = currentState;
}

VitalSample readVitals() {
  float temperatureC = dht.readTemperature();
  float humidityPct = dht.readHumidity();

  if (isnan(temperatureC)) {
    temperatureC = 0.0;
  }
  if (isnan(humidityPct)) {
    humidityPct = 0.0;
  }

  int bpm = calculateBpm();
  String alerts = buildAlerts(temperatureC, bpm);

  digitalWrite(LED_PIN, alerts.length() > 0 ? HIGH : LOW);

  return {
    PATIENT_ID,
    isoTimestamp(),
    temperatureC,
    humidityPct,
    bpm,
    alerts
  };
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);

  Serial.println("CardioIA Fase 3 inicializado.");
  Serial.println("Troque a variavel wifiConnected para simular modo offline/online.");
  Serial.println("Para usar HiveMQ Cloud, ajuste MQTT_HOST, MQTT_PORT, MQTT_USE_AUTH, MQTT_USERNAME e MQTT_PASSWORD.");
}

void loop() {
  capturePulse();
  maintainConnections();
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastSensorRead < SENSOR_INTERVAL_MS) {
    delay(10);
    return;
  }

  lastSensorRead = now;
  VitalSample sample = readVitals();

  if (!wifiConnected) {
    enqueueSample(sample);
    Serial.println("OFFLINE - amostra armazenada localmente.");
    return;
  }

  flushPendingSamples();

  if (!publishSample(sample)) {
    enqueueSample(sample);
    Serial.println("Falha no MQTT - amostra retornou para a fila local.");
  }
}
