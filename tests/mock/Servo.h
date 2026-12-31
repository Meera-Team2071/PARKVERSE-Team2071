#pragma once
// A small stand-in for Arduino calls. Used by the desktop tests only.
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <sstream>

using byte = uint8_t;
const int LOW = 0, HIGH = 1, INPUT = 0, INPUT_PULLUP = 2, OUTPUT = 1;
int pins[20] = {}, modes[20] = {};
uint32_t clockMs = 0;
int servoPinUsed = -1, angle = -1, echoPinUsed = -1;
unsigned long pulseWidth = 0;
int pings = 0;

struct Servo {
  void attach(int pin) { servoPinUsed = pin; }
  void write(int value) { angle = value; }
};
struct SerialMock {
  std::ostringstream log;
  void begin(int value) { assert(value == 9600); }
  template <typename T> void print(T x) { log << x; }
  template <typename T> void println(T x) { log << x << '\n'; }
  void print(float x, int places) {
    log << std::fixed << std::setprecision(places) << x;
  }
  void println() { log << '\n'; }
} Serial;

uint32_t millis() { return clockMs; }
void pinMode(int p, int m) { modes[p] = m; }
void digitalWrite(int p, int value) { pins[p] = value; }
int digitalRead(int p) { return pins[p]; }
void delay(unsigned long ms) { clockMs += ms; }
void delayMicroseconds(unsigned int) {}
unsigned long pulseIn(int pin, int level, unsigned long timeout) {
  assert(level == HIGH && timeout == 30000UL);
  echoPinUsed = pin;
  ++pings;
  return pulseWidth;
}
