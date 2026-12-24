// ===== CarSensor.h =====  LINH KIEN: cam bien hong ngoai FC-51
// Trach nhiem: phat hien xe dang o vi tri barie (co chong nhieu).
#pragma once
#include <Arduino.h>

class CarSensor {
public:
  explicit CarSensor(uint8_t pin, uint16_t debounceMs = 50);
  void begin();
  void update();                 // goi lien tuc trong loop()
  bool isCarPresent() const;     // trang thai on dinh
  bool carJustLeft();            // true 1 lan khi xe vua di qua het
private:
  uint8_t  _pin;
  uint16_t _debounce;
  bool     _stable, _lastRaw, _leftEvent;
  uint32_t _lastChange;
};
