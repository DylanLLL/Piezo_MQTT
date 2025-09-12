// // ---------- USER CONFIG ----------
// const char* ssid     = "Dylan";
// const char* password = "koenigsegg";
// const char* mqttServer = "192.168.37.222";
// const int   mqttPort   = 1883;
// const char* clientID   = "cluster_1";
// const char* topic      = "piezo/1/sensor";
// #define LED_BUILTIN 2

// ---------- Piezo Inputs ----------
// const int piezoPins[] = {32, 33, 34, 35};  // ADC1 pins
// const int piezoCount = sizeof(piezoPins) / sizeof(piezoPins[0]);
const int piezoPins[] = {32};  // ADC1 pins
const int piezoCount = 1;
float smoothedValues[piezoCount] = {0};

// // ---------- Dance Floor Settings ----------
// const float alpha           = 0.10; //0.10
// const float noiseThreshold  = 50.0;
// const float maxIncrement    = 10.0;
// const float decayRatePS     = 200.0; //20.0
// const unsigned long interval         = 25;
// const unsigned long publishInterval  = 35;

// ---------- Auxiliary variables --------

float energyLevel = 0.0;

unsigned long prevMillis        = 0;
unsigned long lastPublishMillis = 0;

// ---------- LED / Relay Outputs --------
#define LED1 16
#define LED2 17
#define LED3 18
#define LED4 19
float energyThreshold = 40.0;

// ---------- Energy Harvester Settings ----------
float alpha           = 0.07; //0.10
float noiseThreshold  = 50.0;
float maxIncrement    = 10.0;
float decayRatePS     = 175.0; //20.0
unsigned long interval         = 15;
unsigned long publishInterval  = 25;

String inputString = "";  // buffer for serial input
bool stringComplete = false;