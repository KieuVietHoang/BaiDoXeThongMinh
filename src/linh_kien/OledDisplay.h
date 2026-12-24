// ===== OledDisplay.h =====  LINH KIEN: OLED 0.96" SSD1306 128x64 I2C
// Thu vien: SSD1306Ascii (Bill Greiman) - chi hien chu, ton rat it RAM.
// (Khong dung Adafruit_SSD1306 vi no can 1 KB RAM, UNO chi co 2 KB.)
#pragma once
#include "Display.h"
#include <Wire.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>

class OledDisplay : public Display {
public:
  explicit OledDisplay(uint8_t addr);
  void begin() override;
  void showMessage(const String &line1, const String &line2 = "") override;
  void showWelcome(uint8_t freeSlots, uint8_t maxSlots) override;
  void showFee(uint32_t minutes, uint32_t fee) override;
private:
  void printLine(const String &text);   // chu to neu ngan, chu nho neu dai
  uint8_t          _addr;
  SSD1306AsciiWire _oled;
};
