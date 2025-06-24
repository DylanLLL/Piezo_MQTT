// ---------- USER‑TUNABLE PARAMETERS ----------
const int   piezoPin        = 34;      // ADC1 pin on ESP32
const float alpha           = 0.10;    // low‑pass filter factor (0–1)
const float noiseThreshold  = 50.0;   // ignore anything below this (0‑4095 scale)
const float maxIncrement    = 10.0;    // hardest stomp adds this much per update
const float decayRatePS     = 3.5;     // energy units to subtract per SECOND
const unsigned long interval = 50;     // update period in ms (20 Hz)
// --------------------------------------------

float  smoothedValue = 0.0;
float  energyLevel   = 0.0;

unsigned long prevMillis       = 0;
unsigned long lastActivityTime = 0;

// Template ID, Device Name and Auth Token are provided by the Blynk.Cloud
// See the Device Info tab, or Template settings
#define BLYNK_TEMPLATE_ID "TMPL6951KFXww"
#define BLYNK_TEMPLATE_NAME "Piezoelectricity"
#define BLYNK_AUTH_TOKEN "Bty_aFAZxccseCKcqB9gxLOlY6KahAos"

// Comment this out to disable prints and save space
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Dylan";
char pass[] = "koenigsegg";

BlynkTimer timer;