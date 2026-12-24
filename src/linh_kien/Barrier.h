// ===== Barrier.h =====  LINH KIEN: dong co servo (thanh chan barie)
// Trach nhiem: mo / dong barie, biet trang thai hien tai.
#pragma once
#include <Servo.h>

class Barrier {
public:
  Barrier(uint8_t pin, uint8_t closedAngle, uint8_t openAngle);
  void begin();
  void open();
  void close();
  bool isOpen() const;
  uint32_t openedAt() const;   // thoi diem mo (millis)
private:
  Servo   _servo;
  uint8_t _pin, _closed, _opened;
  bool    _isOpen;
  uint32_t _openedAt;
};
