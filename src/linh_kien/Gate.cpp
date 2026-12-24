#include "Gate.h"

Gate::Gate(const char *name, GateRole role, uint8_t ssPin, uint8_t rstPin,
           uint8_t servoPin, uint8_t irPin, uint8_t closedAngle, uint8_t openAngle)
  : _name(name), _role(role), _rfid(ssPin, rstPin),
    _barrier(servoPin, closedAngle, openAngle), _sensor(irPin), _readerOk(false) {}

void Gate::deselectReader() { _rfid.deselect(); }

void Gate::begin() {
  _barrier.begin();
  _sensor.begin();
  _rfid.begin();
  _readerOk = _rfid.isConnected();
}

void Gate::update() { _sensor.update(); }

bool Gate::readCard(String &uidOut) {
  if (!_readerOk || _barrier.isOpen()) return false;   // dang mo thi khong nhan the moi
  return _rfid.readCard(uidOut);
}

void Gate::open()          { _barrier.open(); }
void Gate::close()         { _barrier.close(); }
bool Gate::isOpen() const  { return _barrier.isOpen(); }

bool Gate::shouldAutoClose(uint32_t timeoutMs) {
  if (!_barrier.isOpen()) return false;
  bool passed  = _sensor.carJustLeft();
  bool timeout = (millis() - _barrier.openedAt() > timeoutMs) && !_sensor.isCarPresent();
  return passed || timeout;
}

bool Gate::readerOk() const      { return _readerOk; }
GateRole Gate::role() const      { return _role; }
void Gate::setRole(GateRole r)   { _role = r; }
const char *Gate::name() const   { return _name; }
