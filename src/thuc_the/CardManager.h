// ===== CardManager.h =====  CHUC NANG: quan ly the & trang thai xe
// Trach nhiem: dang ky the, kiem tra the hop le, ghi nhan xe vao/ra,
//              dem so xe trong bai.
#pragma once
#include "../../Config.h"
#include "ParkingCard.h"

class CardManager {
public:
  CardManager();
  bool registerCard(const String &uid);
  bool removeCard(const String &uid);
  ParkingCard* find(const String &uid);   // nullptr neu the khong hop le
  void checkIn(ParkingCard &card);
  uint32_t checkOut(ParkingCard &card);   // tra ve so ms da gui xe
  uint8_t parkedCount() const;
  uint8_t freeSlots() const;
  bool isFull() const;
private:
  ParkingCard _cards[MAX_CARDS];
  uint8_t     _count;
};
