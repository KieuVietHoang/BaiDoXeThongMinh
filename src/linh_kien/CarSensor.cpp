#include "CarSensor.h"

CarSensor::CarSensor(uint8_t pin, uint16_t debounceMs)
  : _pin(pin), _debounce(debounceMs), _stable(false), _lastRaw(false),
    _leftEvent(false), _lastChange(0) {}

void CarSensor::begin() { pinMode(_pin, INPUT); }

void CarSensor::update() {
  bool raw = (digitalRead(_pin) == LOW);   // FC-51: LOW = co vat can
  if (raw != _lastRaw) { _lastRaw = raw; _lastChange = millis(); }
  if (millis() - _lastChange >= _debounce && raw != _stable) {
    if (_stable && !raw) _leftEvent = true;   // co xe -> het xe
    _stable = raw;
  }
}

bool CarSensor::isCarPresent() const { return _stable; }

bool CarSensor::carJustLeft() {
  bool e = _leftEvent;
  _leftEvent = false;
  return e;
}
