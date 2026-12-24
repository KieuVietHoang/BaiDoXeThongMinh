#include "Barrier.h"

Barrier::Barrier(uint8_t pin, uint8_t closedAngle, uint8_t openAngle)
  : _pin(pin), _closed(closedAngle), _opened(openAngle), _isOpen(false), _openedAt(0) {}

void Barrier::begin() {
  _servo.attach(_pin);
  close();
}

void Barrier::open() {
  _servo.write(_opened);
  _isOpen = true;
  _openedAt = millis();
}

void Barrier::close() {
  _servo.write(_closed);
  _isOpen = false;
}

bool Barrier::isOpen() const     { return _isOpen; }
uint32_t Barrier::openedAt() const { return _openedAt; }
