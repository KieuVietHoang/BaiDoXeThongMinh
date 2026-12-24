#include "../../Config.h"
#if USE_OLED       // chi bien dich khi dung OLED
#include "OledDisplay.h"

OledDisplay::OledDisplay(uint8_t addr) : _addr(addr) {}

void OledDisplay::begin() {
  Wire.begin();
  Wire.setClock(400000L);
  _oled.begin(&Adafruit128x64, _addr);
  _oled.setFont(System5x7);
  _oled.clear();
}

// Man 128x64 voi font 5x7: chu thuong 21 ky tu/dong, chu to (2X) 10 ky tu/dong
void OledDisplay::printLine(const String &text) {
  if (text.length() <= 10) _oled.set2X(); else _oled.set1X();
  _oled.println(text);
  _oled.set1X();
}

void OledDisplay::showMessage(const String &line1, const String &line2) {
  _oled.clear();
  printLine(line1);
  _oled.println();
  if (line2.length()) printLine(line2);
}

void OledDisplay::showWelcome(uint8_t freeSlots, uint8_t maxSlots) {
  _oled.clear();
  _oled.set1X();
  _oled.println("  BAI DO XE THONG MINH");
  _oled.println("---------------------");
  _oled.set2X();
  _oled.println("Trong: " + String(freeSlots));
  _oled.set1X();
  _oled.println();
  _oled.println("Tong cho: " + String(maxSlots));
  _oled.println("Moi quet the...");
}

void OledDisplay::showFee(uint32_t minutes, uint32_t fee) {
  _oled.clear();
  _oled.set1X();
  _oled.println("XE RA - THANH TOAN");
  _oled.println("Thoi gian: " + String(minutes) + " phut");
  _oled.println();
  _oled.set2X();
  _oled.println(String(fee) + "d");
  _oled.set1X();
  _oled.println();
  _oled.println("Cam on quy khach!");
}
#endif
