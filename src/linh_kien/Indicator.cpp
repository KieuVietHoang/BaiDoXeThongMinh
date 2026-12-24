#include "Indicator.h"

Indicator::Indicator(uint8_t greenPin, uint8_t redPin) : _green(greenPin), _red(redPin) {}

void Indicator::begin() {
  pinMode(_green, OUTPUT);
  pinMode(_red, OUTPUT);
  showIdle();
}

void Indicator::showAllowed() { digitalWrite(_green, HIGH); digitalWrite(_red, LOW); }
void Indicator::showDenied()  { digitalWrite(_green, LOW);  digitalWrite(_red, HIGH); }
void Indicator::showIdle()    { digitalWrite(_green, LOW);  digitalWrite(_red, LOW); }

void Indicator::blinkError(uint8_t times) {
  digitalWrite(_green, LOW);
  for (uint8_t i = 0; i < times; i++) {
    digitalWrite(_red, HIGH); delay(150);
    digitalWrite(_red, LOW);  delay(150);
  }
}
