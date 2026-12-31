#include <iostream>
#include "../sketches/OneBay/OneBay.ino"

const unsigned long NEAR = 466, FAR = 1458, MISSING = 0;
void reset() {
  clockMs = lastStatusAt = lastSampleAt = gateOpenedAt = clearSince = 0;
  gateOpen = timingClear = slotOccupied = false;
  Serial.log.str("");
  setup();
  assert(angle == 0 && servoPinUsed == 9);
  assert(modes[2] == INPUT_PULLUP && modes[6] == OUTPUT && modes[7] == INPUT);
}
void step(uint32_t ms, int freeBay, unsigned long pulse, int expected) {
  clockMs = ms;
  pins[2] = freeBay;
  pulseWidth = pulse;
  loop();
  assert(echoPinUsed == 7 && angle == expected);
  assert(gateOpen == (expected == 90));
  assert(pins[4] == freeBay && pins[5] == !freeBay);
}
void pass(const char *name) { std::cout << "PASS " << name << "\n"; }

int main() {
  reset();
  step(100, HIGH, FAR, 0);
  step(200, LOW, NEAR, 0);
  step(300, HIGH, NEAR, 90);
  pass("Free, occupied and approaching car");

  reset();
  step(100, HIGH, NEAR, 90);
  for (int n=200; n<3100; n+=100) step(n, HIGH, FAR, 90);
  step(3100, HIGH, FAR, 0);
  pass("Three-second minimum");

  reset();
  step(100, HIGH, NEAR, 90);
  for (int n=200; n<=3600; n+=100) step(n, LOW, NEAR, 90);
  assert(Serial.log.str().find("SLOT:OCCUPIED,AVAIL:0,GATE:OPEN") != std::string::npos);
  pass("Bay fills while car is at the entrance");

  reset();
  step(500, HIGH, MISSING, 0);
  assert(Serial.log.str().find("DIST:NO_ECHO") != std::string::npos);
  pass("Missing echo cannot open a closed gate");

  reset();
  step(100, HIGH, NEAR, 90);
  for (int n=200; n<3100; n+=100) step(n, HIGH, NEAR, 90);
  step(3100, HIGH, MISSING, 90);
  for (int n=3200; n<3700; n+=100) step(n, HIGH, FAR, 90);
  step(3700, HIGH, FAR, 0);
  pass("Missing echo at the three-second mark and recovery");

  for (auto interruption : {MISSING, NEAR}) {
    reset();
    step(100, HIGH, NEAR, 90);
    for (int n=200; n<=3000; n+=100) step(n, HIGH, NEAR, 90);
    for (int n=3100; n<=3500; n+=100) step(n, HIGH, FAR, 90);
    step(3600, HIGH, interruption, 90);
    for (int n=3700; n<4200; n+=100) step(n, HIGH, FAR, 90);
    step(4200, HIGH, FAR, 0);
    pass(interruption == NEAR ? "Returning car restarts the clear timer"
                              : "Lost echo restarts the clear timer");
  }

  reset();
  step(100, HIGH, NEAR, 90);
  step(200, HIGH, FAR, 90);
  for (int n=4000; n<4500; n+=100) step(n, HIGH, FAR, 90);
  step(4500, HIGH, FAR, 0);
  pass("Stalled samples cannot count as clear time");

  reset();
  step(100, HIGH, 875, 0);   // just beyond 15 cm
  step(200, HIGH, 874, 90);  // just within 15 cm
  reset();
  distanceCm = 15.0f;
  updateGate(123);
  assert(gateOpen);
  pass("15 cm boundary");

  reset();
  int oldPings = pings;
  clockMs=79;
  loop();
  assert(pings==oldPings);
  step(80, HIGH, FAR, 0);
  assert(pings==oldPings+1);
  pass("Minimum measurement interval");

  reset();
  const uint32_t base = UINT32_MAX-1599u;
  step(base, HIGH, NEAR, 90);
  for (uint32_t n=100; n<3000; n+=100) step(base+n, HIGH, FAR, 90);
  step(base+3000, HIGH, FAR, 0);
  pass("Clock rollover");
}
