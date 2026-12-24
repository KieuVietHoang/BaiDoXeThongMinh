// ===== Indicator.h =====  LINH KIEN: den LED xanh / do
// Trach nhiem: bao trang thai cho nguoi lai xe.
//   Xanh = duoc vao/ra, Do = tu choi / bai day, nhay do = loi.
#pragma once
#include <Arduino.h>

class Indicator {
public:
  Indicator(uint8_t greenPin, uint8_t redPin);
  void begin();
  void showAllowed();    // xanh sang, do tat
  void showDenied();     // do sang, xanh tat
  void showIdle();       // tat ca tat
  void blinkError(uint8_t times = 3);
private:
  uint8_t _green, _red;
};
