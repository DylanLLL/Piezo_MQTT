#include "config.h"
// int pot=26;

// // DIGITAL WRITE TO BLYNK
// BLYNK_WRITE(V0){
//   int pinValue=param.asInt();
//   digitalWrite(25, pinValue);
// }

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max){
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void setup()
{
  // pinMode(pot,INPUT);
  // pinMode(25,OUTPUT);
  // Debug console
  Serial.begin(115200);

  Blynk.begin(auth, ssid, pass);
}

void loop()
{
  // Blynk.run();
  // int potvalue=analogRead(36);
  // Blynk.virtualWrite(V1,potvalue);

  // --- Read & smooth every loop ---
  int raw = analogRead(piezoPin);
  smoothedValue = alpha * raw + (1 - alpha) * smoothedValue;

  // --- Execute main update at fixed interval ---
  unsigned long now = millis();
  if (now - prevMillis >= interval) {
    unsigned long dt = now - prevMillis;     // Δt in ms
    prevMillis = now;

    // Map piezo value to an increment amount
    float increment = 0.0;
    if (smoothedValue > noiseThreshold) {
      increment = mapFloat(smoothedValue, noiseThreshold, 4095,
                           0.0, maxIncrement);
      energyLevel += increment;
      lastActivityTime = now; // record “activity” time
    }

    // --- Decay section ---
    // If no meaningful activity since the last interval, subtract decay
    if (increment == 0.0 && energyLevel > 0.0) {
      float decay = (decayRatePS * dt) / 1000.0;  // scale by real Δt
      energyLevel -= decay;
      if (energyLevel < 0.0) energyLevel = 0.0;
    }
    Serial.println(energyLevel);
  }

  Blynk.virtualWrite(V0, energyLevel);
}