#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"

const int debounceDelay = 150;
const int threshold = 850;       
unsigned long lastTriggerTime[4]; 
bool ledState[4];  

WiFiClient espClient;
PubSubClient client(espClient);

// ---------- Functions ----------
float mapFloat(float x, float in_min, float in_max,
               float out_min, float out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// void triggerLamp(int idx, int ledPin){
//   if (analogRead(piezoPins[idx]) != 0){
//     digitalWrite(ledPin, LOW);
//   }
//   else{
//     digitalWrite(ledPin, HIGH);
//   }
// }

// void triggerLamp(int idx, int ledPin){
//   int piezoValue = analogRead(piezoPins[idx]);

//   if (piezoValue > threshold) {   // only react if stomp is strong enough
//     unsigned long currentTime = millis();
//     if (currentTime - lastTriggerTime[idx] > debounceDelay) {
//       // Toggle LED state
//       ledState[idx] = !ledState[idx];
//       digitalWrite(ledPin, ledState[idx] ? LOW : HIGH);
//       lastTriggerTime[idx] = currentTime;
//     }
//   }
// }

void triggerLamp(int idx, int ledPin){
  int piezoValue = analogRead(piezoPins[idx]);

  if (piezoValue > threshold) {   // only react if stomp is strong enough
    unsigned long currentTime = millis();
    if (currentTime - lastTriggerTime[idx] > debounceDelay) {
      // Toggle LED state
      ledState[idx] = !ledState[idx];
      digitalWrite(ledPin, ledState[idx] ? LOW : HIGH);
      lastTriggerTime[idx] = currentTime;
    }
  }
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
      digitalWrite(LED_BUILTIN, HIGH);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      delay(2000);
    }
  }
}

// -------- Serial Parser --------
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '\n') {  // command ended
      stringComplete = true;
    } else {
      inputString += inChar;
    }
  }
}

void handleSerialCommand() {
  if (stringComplete) {
    inputString.trim();

    if (inputString.startsWith("alpha=")) {
      alpha = inputString.substring(6).toFloat();
      Serial.print("Updated alpha: "); Serial.println(alpha);
    } 
    else if (inputString.startsWith("maxIncrement=")) {
      maxIncrement = inputString.substring(13).toFloat();
      Serial.print("Updated maxIncrement: "); Serial.println(maxIncrement);
    } 
    else if (inputString.startsWith("decayRate=")) {
      decayRatePS = inputString.substring(12).toFloat();
      Serial.print("Updated decayRate: "); Serial.println(decayRatePS);
    } 
    else {
      Serial.println("Unknown command. Use alpha=, maxIncrement=, decayRatePS=");
    }

    inputString = "";
    stringComplete = false;
  }
}

void setup() {
  Serial.begin(115200);
  setupWiFi();
  client.setServer(mqttServer, mqttPort);

  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(LED3,OUTPUT);
  pinMode(LED4,OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);
  digitalWrite(LED4, HIGH);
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
    } 
    else if (energyLevel > 0) {
      float decay = (decayRatePS * dt) / 1000.0;
      energyLevel -= decay;
      if (energyLevel < 0.0) energyLevel = 0.0;
    }

    // --- Debug ---
    // Serial.print("Energy Level: ");
    // Serial.println(energyLevel);
    Serial.print("Raw Energy: ");
    Serial.println(analogRead(piezoPins[0]));
  }

  // --- MQTT Publish ---
  if (now - lastPublishMillis >= publishInterval) {
    lastPublishMillis = now;
    char payload[16];
    dtostrf(energyLevel, 6, 2, payload);
    client.publish(topic, payload);
  }

  // triggerLamp(0, LED1);
  triggerLamp(0, LED1);
  handleSerialCommand();
}
