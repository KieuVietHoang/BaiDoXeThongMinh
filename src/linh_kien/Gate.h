// ===== Gate.h =====  CUM LINH KIEN: mot cong ra/vao
// Gom 3 linh kien cua 1 cong: dau doc RFID + barie servo + cam bien IR.
// Vai tro: ENTRY (chi cho vao), EXIT (chi cho ra), BOTH (1 cong lam ca 2).
#pragma once
#include "RfidReader.h"
#include "Barrier.h"
#include "CarSensor.h"

enum class GateRole { ENTRY, EXIT, BOTH };

class Gate {
public:
  Gate(const char *name, GateRole role, uint8_t ssPin, uint8_t rstPin,
       uint8_t servoPin, uint8_t irPin, uint8_t closedAngle, uint8_t openAngle);
  void deselectReader();
  void begin();
  void update();                     // goi lien tuc trong loop()
  bool readCard(String &uidOut);
  void open();
  void close();
  bool isOpen() const;
  bool shouldAutoClose(uint32_t timeoutMs);  // xe da qua / het thoi gian cho
  bool readerOk() const;
  GateRole role() const;
  void setRole(GateRole r);
  const char *name() const;
private:
  const char *_name;
  GateRole    _role;
  RfidReader  _rfid;
  Barrier     _barrier;
  CarSensor   _sensor;
  bool        _readerOk;
};
