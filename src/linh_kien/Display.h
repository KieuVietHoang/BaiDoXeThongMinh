// ===== Display.h =====  LINH KIEN: man hinh (lop truu tuong)
// Trach nhiem: hien thi thong bao va so cho trong.
// Hai lop con: LcdDisplay (LCD 16x2 I2C) va OledDisplay (OLED 0.96" I2C).
// ParkingController chi biet Display, nen doi man hinh khong phai sua controller.
#pragma once
#include <Arduino.h>

class Display {
public:
  virtual ~Display() {}
  virtual void begin() = 0;
  virtual void showMessage(const String &line1, const String &line2 = "") = 0;

  virtual void showWelcome(uint8_t freeSlots, uint8_t maxSlots) {
    showMessage("BAI DO XE TM", "Trong: " + String(freeSlots) + "/" + String(maxSlots));
  }
  virtual void showFee(uint32_t minutes, uint32_t fee) {
    showMessage("TG: " + String(minutes) + " phut", "Tien: " + String(fee) + "d");
  }
};
