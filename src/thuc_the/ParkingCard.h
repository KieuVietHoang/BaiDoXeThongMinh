// ===== ParkingCard.h =====  LOP THUC THE (entity): mot the xe
#pragma once
#include <Arduino.h>

struct ParkingCard {
  String   uid;          // ma the RFID
  bool     isParked;     // xe dang o trong bai?
  uint32_t entryTime;    // thoi diem vao (millis)
};
