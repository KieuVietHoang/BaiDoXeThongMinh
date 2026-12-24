// ===== LcdDisplay.h =====  LINH KIEN: LCD 16x2 I2C
// Thu vien: LiquidCrystal I2C (Frank de Brabander)
#pragma once
#include "Display.h"
#include <LiquidCrystal_I2C.h>

class LcdDisplay : public Display {
public:
  LcdDisplay(uint8_t addr, uint8_t cols, uint8_t rows);
  void begin() override;
  void showMessage(const String &line1, const String &line2 = "") override;
private:
  LiquidCrystal_I2C _lcd;
};
