// PARKVERSE | Team 2071 | Arduino Uno classroom simulation
// One bay, one entrance. Based on the team's single-bay sketch.
// In Tinkercad, a button from D2 to GND can stand in for the IR sensor.
// Hold the button to represent a parked car. Release it for a free bay.

#include <Servo.h>

const byte IR_SLOT_PIN = 2;   // Active LOW
const byte GREEN_LED_PIN = 4;
const byte RED_LED_PIN = 5;
const byte TRIG_PIN = 6;
const byte ECHO_PIN = 7;
const byte SERVO_PIN = 9;

const int OPEN_DISTANCE_CM = 15;
const uint32_t GATE_OPEN_TIME_MS = 3000;  // Minimum from opening
const uint32_t CLEAR_TIME_MS = 500;       // Also require clear readings
const uint32_t STATUS_INTERVAL_MS = 500;
const uint32_t SAMPLE_INTERVAL_MS = 80;
const uint32_t MAX_SAMPLE_GAP_MS = 250;

Servo gateServo;
bool slotOccupied = false;
bool gateOpen = false;
bool timingClear = false;
float distanceCm = -1.0f;
uint32_t gateOpenedAt = 0;
uint32_t clearSince = 0;
uint32_t lastStatusAt = 0;
uint32_t lastSampleAt = 0;

void setup() {
  pinMode(IR_SLOT_PIN, INPUT_PULLUP);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);
  Serial.begin(9600);
  Serial.println("PARKVERSE | Team 2071 | One gate, one bay");
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1.0f;  // Unknown distance
  return duration * 0.0343f / 2.0f;
}

void updateGate(uint32_t now) {
  if (distanceCm <= 0) {
    // Loss of echo cannot confirm that the entrance is clear.
    timingClear = false;
    return;
  }
  if (distanceCm <= OPEN_DISTANCE_CM) {
    timingClear = false;
    if (!slotOccupied && !gateOpen) {
      gateServo.write(90);
      gateOpen = true;
      gateOpenedAt = now;
    }
    return;
  }
  if (!gateOpen) return;

  if (!timingClear) {
    timingClear = true;
    clearSince = now;
  }
  if (now - gateOpenedAt >= GATE_OPEN_TIME_MS &&
      now - clearSince >= CLEAR_TIME_MS) {
    gateServo.write(0);
    gateOpen = false;
    timingClear = false;
  }
}

void updateLed() {
  digitalWrite(GREEN_LED_PIN, slotOccupied ? LOW : HIGH);
  digitalWrite(RED_LED_PIN, slotOccupied ? HIGH : LOW);
}

void printStatus(uint32_t now) {
  if (now - lastStatusAt < STATUS_INTERVAL_MS) return;
  lastStatusAt = now;
  Serial.print("SLOT:");
  Serial.print(slotOccupied ? "OCCUPIED" : "FREE");
  Serial.print(",AVAIL:");
  Serial.print(slotOccupied ? 0 : 1);
  Serial.print(",GATE:");
  Serial.print(gateOpen ? "OPEN" : "CLOSED");
  Serial.print(",DIST:");
  if (distanceCm <= 0) {
    Serial.println("NO_ECHO");
  } else {
    Serial.print(distanceCm, 1);
    Serial.println("cm");
  }
}

void loop() {
  const uint32_t start = millis();
  if (start - lastSampleAt < SAMPLE_INTERVAL_MS) return;
  if (start - lastSampleAt > MAX_SAMPLE_GAP_MS) timingClear = false;
  lastSampleAt = start;

  slotOccupied = (digitalRead(IR_SLOT_PIN) == LOW);
  distanceCm = readDistanceCm();
  const uint32_t now = millis();
  updateLed();
  updateGate(now);
  printStatus(now);
}
