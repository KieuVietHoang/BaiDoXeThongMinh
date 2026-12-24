#include "../../Config.h"
#if !USE_OLED      // chi bien dich khi dung LCD (khong can cai thu vien LCD neu dung OLED)
#include "LcdDisplay.h"

LcdDisplay::LcdDisplay(uint8_t addr, uint8_t cols, uint8_t rows) : _lcd(addr, cols, rows) {}

void LcdDisplay::begin() {
  _lcd.init();
  _lcd.backlight();
}

void LcdDisplay::showMessage(const String &line1, const String &line2) {
  _lcd.clear();
  _lcd.setCursor(0, 0); _lcd.print(line1);
  _lcd.setCursor(0, 1); _lcd.print(line2);
}
#endif
