// ---------- USER‑TUNABLE PARAMETERS ----------
const int   piezoPin        = 34;      // ADC1 pin on ESP32
const float alpha           = 0.10;    // low‑pass filter factor (0–1)
const float noiseThreshold  = 50.0;   // ignore anything below this (0‑4095 scale)
const float maxIncrement    = 10.0;    // hardest stomp adds this much per update
const float decayRatePS     = 2.0;     // energy units to subtract per SECOND
const unsigned long interval = 30;     // update period in ms (20 Hz)
// --------------------------------------------

float  smoothedValue = 0.0;
float  energyLevel   = 0.0;

unsigned long prevMillis       = 0;
unsigned long lastActivityTime = 0;

float mapFloat(float x, float in_min, float in_max,
               float out_min, float out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void setup() {
  Serial.begin(115200);
}

void loop() {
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

    //--- Output for debugging ---
    Serial.print("Piezo: ");
    Serial.print(smoothedValue, 1);
    Serial.print("  Inc: ");
    Serial.print(increment, 2);
    Serial.print("  Energy: ");
    Serial.println(energyLevel);
  }
}
