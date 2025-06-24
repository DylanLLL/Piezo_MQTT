#include <WiFi.h>
#include <PubSubClient.h>

// ---------- USER CONFIG ----------
const char* ssid     = "Dylan";
const char* password = "koenigsegg";
const char* mqttServer = "192.168.43.241";
const int   mqttPort   = 1884;
const char* clientID   = "cluster_1";
const char* topic      = "piezo/2/sensor";

// ---------- Piezo Inputs ----------
// const int piezoPins[] = {32, 33, 34, 35};  // ADC1 pins
// const int piezoCount = sizeof(piezoPins) / sizeof(piezoPins[0]);
const int piezoPins[] = {32};  // ADC1 pins
const int piezoCount = 1;
float smoothedValues[piezoCount] = {0};

// ---------- Settings ----------
const float alpha           = 0.10;
const float noiseThreshold  = 50.0;
const float maxIncrement    = 10.0;
const float decayRatePS     = 6.0;
const unsigned long interval         = 30;
const unsigned long publishInterval  = 50;

WiFiClient espClient;
PubSubClient client(espClient);

float energyLevel = 0.0;

unsigned long prevMillis        = 0;
unsigned long lastPublishMillis = 0;

// ---------- Helpers ----------
float mapFloat(float x, float in_min, float in_max,
               float out_min, float out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void setupWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: "); Serial.println(WiFi.localIP());
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");
    if (client.connect(clientID)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setupWiFi();
  client.setServer(mqttServer, mqttPort);
}

void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop();

  unsigned long now = millis();
  if (now - prevMillis >= interval) {
    unsigned long dt = now - prevMillis;
    prevMillis = now;

    float totalIncrement = 0.0;

    // --- Read all piezo pins ---
    for (int i = 0; i < piezoCount; i++) {
      int raw = analogRead(piezoPins[i]);
      smoothedValues[i] = alpha * raw + (1 - alpha) * smoothedValues[i];

      if (smoothedValues[i] > noiseThreshold) {
        float inc = mapFloat(smoothedValues[i], noiseThreshold, 4095, 0.0, maxIncrement);
        totalIncrement += inc;
      }
    }

    // --- Add increments to energy level ---
    if (totalIncrement > 0) {
      energyLevel += totalIncrement;
    } else if (energyLevel > 0) {
      float decay = (decayRatePS * dt) / 1000.0;
      energyLevel -= decay;
      if (energyLevel < 0.0) energyLevel = 0.0;
    }

    // --- Debug ---
    Serial.print("Energy Level: ");
    Serial.println(energyLevel);
  }

  // --- MQTT Publish ---
  if (now - lastPublishMillis >= publishInterval) {
    lastPublishMillis = now;
    char payload[16];
    dtostrf(energyLevel, 6, 2, payload);
    client.publish(topic, payload);
  }
}
