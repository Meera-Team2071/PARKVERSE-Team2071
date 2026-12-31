#include <Servo.h>

// ---------- Pins ----------
const byte IR_SLOT_PIN  = 2;   // IR sensor: LOW = occupied
const byte GREEN_LED_PIN = 4;
const byte RED_LED_PIN   = 5;
const byte TRIG_PIN      = 6;
const byte ECHO_PIN      = 7;
const byte SERVO_PIN     = 9;

// ---------- Settings ----------
const int OPEN_DISTANCE_CM = 15;
const unsigned long GATE_OPEN_TIME_MS = 3000;
const unsigned long STATUS_INTERVAL_MS = 500;

Servo gateServo;

bool slotOccupied = false;
bool gateOpen = false;
float distanceCm = 0;

unsigned long gateOpenedAt = 0;
unsigned long lastStatusAt = 0;
unsigned long ultrasonicStartedAt = 0;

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
  Serial.println("Smart Parking System");
  Serial.println("One gate - one parking slot");
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 400;
  }

  return duration * 0.0343f / 2.0f;
}

void openGate() {
  if (!gateOpen) {
    gateServo.write(90);
    gateOpen = true;
    gateOpenedAt = millis();
  }
}

void closeGate() {
  if (gateOpen) {
    gateServo.write(0);
    gateOpen = false;
  }
}

void updateLed() {
  if (slotOccupied) {
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  } else {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);
  }
}

void printStatus() {
  if (millis() - lastStatusAt < STATUS_INTERVAL_MS) {
    return;
  }

  lastStatusAt = millis();

  Serial.print("SLOT:");
  Serial.print(slotOccupied ? "OCCUPIED" : "FREE");

  Serial.print(",AVAIL:");
  Serial.print(slotOccupied ? 0 : 1);

  Serial.print(",GATE:");
  Serial.print(gateOpen ? "OPEN" : "CLOSED");

  Serial.print(",DIST:");
  Serial.print(distanceCm, 1);

  Serial.println("cm");
}

void loop() {
  // IR sensor is active LOW
  slotOccupied = (digitalRead(IR_SLOT_PIN) == LOW);

  // Read ultrasonic distance
  distanceCm = readDistanceCm();

  bool carAtEntrance =
      (distanceCm > 0 && distanceCm <= OPEN_DISTANCE_CM);

  // Open only if entrance is occupied and parking slot is free
  if (carAtEntrance && !slotOccupied && !gateOpen) {
    openGate();
  }

  // Keep gate open at least 3 seconds
  if (gateOpen &&
      millis() - gateOpenedAt >= GATE_OPEN_TIME_MS &&
      distanceCm > OPEN_DISTANCE_CM) {
    closeGate();
  }

  updateLed();
  printStatus();
  }
