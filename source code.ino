
/*
  PROJECT: WRONG-WAY VEHICLE DETECTION SYSTEM
  CONTROLLER: ESP32 DEVKIT V1

  INPUTS:
  IR SENSOR 1 -> GPIO 14
  IR SENSOR 2 -> GPIO 27

  OUTPUTS:
  RED LED    -> GPIO 26
  BUZZER     -> GPIO 25

  DETECTION LOGIC:
  S1 -> S2 : NORMAL DIRECTION
  S2 -> S1 : WRONG-WAY DETECTED
*/

#include <Arduino.h>

// Pin definitions
#define IR_SENSOR_1 14
#define IR_SENSOR_2 27
#define LED_PIN     26
#define BUZZER_PIN  25

// Configuration
const bool SENSOR_ACTIVE_LOW = true;
const unsigned long DEBOUNCE_MS = 40;
const unsigned long DETECTION_TIMEOUT = 1500;
const unsigned long ALERT_DURATION = 1500;

// Detection states
enum State {
  IDLE,
  WAIT_FOR_S2,
  WAIT_FOR_S1,
  WAIT_FOR_CLEAR
};

State currentState = IDLE;

// Sensor variables
bool stableS1 = false;
bool stableS2 = false;

bool previousRawS1 = false;
bool previousRawS2 = false;

unsigned long changeTimeS1 = 0;
unsigned long changeTimeS2 = 0;

bool edgeS1 = false;
bool edgeS2 = false;

unsigned long sequenceTime = 0;
unsigned long alertTime = 0;

bool alertActive = false;

// Read sensor state
bool readSensor(int pin) {
  int value = digitalRead(pin);

  return SENSOR_ACTIVE_LOW ? (value == LOW) : (value == HIGH);
}

// Update sensor with debounce
void updateSensor(
  int pin,
  bool &stableState,
  bool &previousRaw,
  unsigned long &changeTime,
  bool &activationEdge
) {
  activationEdge = false;

  bool rawState = readSensor(pin);

  if (rawState != previousRaw) {
    previousRaw = rawState;
    changeTime = millis();
  }

  if (millis() - changeTime >= DEBOUNCE_MS) {
    if (stableState != rawState) {
      stableState = rawState;

      if (stableState) {
        activationEdge = true;
      }
    }
  }
}

// Activate violation alert
void activateAlert() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);

  alertActive = true;
  alertTime = millis();

  Serial.println("--------------------------------");
  Serial.println("WARNING: WRONG-WAY VEHICLE!");
  Serial.println("LED ACTIVATED");
  Serial.println("BUZZER ACTIVATED");
  Serial.println("--------------------------------");
}

// Turn off alert
void updateAlert() {
  if (alertActive &&
      millis() - alertTime >= ALERT_DURATION) {

    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    alertActive = false;

    Serial.println("Alert deactivated.");
  }
}

// Reset detection
void resetSystem() {
  currentState = IDLE;
  sequenceTime = 0;

  Serial.println("System ready for next vehicle.");
}

// Initialize system
void setup() {
  Serial.begin(115200);

  pinMode(IR_SENSOR_1, INPUT);
  pinMode(IR_SENSOR_2, INPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize sensor states
  stableS1 = readSensor(IR_SENSOR_1);
  stableS2 = readSensor(IR_SENSOR_2);

  previousRawS1 = stableS1;
  previousRawS2 = stableS2;

  changeTimeS1 = millis();
  changeTimeS2 = millis();

  Serial.println("================================");
  Serial.println(" WRONG-WAY VEHICLE DETECTION");
  Serial.println(" ESP32 + DUAL IR SENSORS");
  Serial.println("================================");

  Serial.println("S1 -> S2 : Normal Direction");
  Serial.println("S2 -> S1 : Wrong-Way Direction");
  Serial.println("System Initialized.");
}

// Main program
void loop() {

  // Read and update both sensors
  updateSensor(
    IR_SENSOR_1, stableS1,
    previousRawS1, changeTimeS1, edgeS1
  );

  updateSensor(
    IR_SENSOR_2, stableS2,
    previousRawS2, changeTimeS2, edgeS2
  );

  // Manage alert duration
  updateAlert();

  switch (currentState) {

    case IDLE:

      if (edgeS1 && !stableS2) {
        currentState = WAIT_FOR_S2;
        sequenceTime = millis();

        Serial.println("Sensor 1 activated first.");
      }

      else if (edgeS2 && !stableS1) {
        currentState = WAIT_FOR_S1;
        sequenceTime = millis();

        Serial.println("Sensor 2 activated first.");
      }

      break;

    case WAIT_FOR_S2:

      if (edgeS2) {
        Serial.println("NORMAL VEHICLE MOVEMENT");
        Serial.println("Direction: S1 -> S2");

        currentState = WAIT_FOR_CLEAR;
      }

      else if (millis() - sequenceTime >=
               DETECTION_TIMEOUT) {

        Serial.println("Detection timeout.");
        currentState = WAIT_FOR_CLEAR;
      }

      break;

    case WAIT_FOR_S1:

      if (edgeS1) {
        Serial.println("WRONG-WAY VEHICLE DETECTED!");
        Serial.println("Direction: S2 -> S1");

        activateAlert();

        currentState = WAIT_FOR_CLEAR;
      }

      else if (millis() - sequenceTime >=
               DETECTION_TIMEOUT) {

        Serial.println("Detection timeout.");
        currentState = WAIT_FOR_CLEAR;
      }

      break;

    case WAIT_FOR_CLEAR:

      // Wait until both sensors are clear
      if (!stableS1 && !stableS2) {
        resetSystem();
      }

      break;
  }

  delay(2);
}
