#include "CardManager.h"

CardManager::CardManager() : _count(0) {}

bool CardManager::registerCard(const String &uid) {
  if (_count >= MAX_CARDS || find(uid) != nullptr) return false;
  _cards[_count++] = { uid, false, 0 };
  return true;
}

bool CardManager::removeCard(const String &uid) {
  for (uint8_t i = 0; i < _count; i++) {
    if (_cards[i].uid == uid) {
      _cards[i] = _cards[--_count];
      return true;
    }
  }
  return false;
}

ParkingCard* CardManager::find(const String &uid) {
  for (uint8_t i = 0; i < _count; i++)
    if (_cards[i].uid == uid) return &_cards[i];
  return nullptr;
}

void CardManager::checkIn(ParkingCard &card) {
  card.isParked  = true;
  card.entryTime = millis();
}

uint32_t CardManager::checkOut(ParkingCard &card) {
  card.isParked = false;
  return millis() - card.entryTime;
}

uint8_t CardManager::parkedCount() const {
  uint8_t n = 0;
  for (uint8_t i = 0; i < _count; i++) if (_cards[i].isParked) n++;
  return n;
}

uint8_t CardManager::freeSlots() const { return MAX_SLOTS - parkedCount(); }
bool    CardManager::isFull()    const { return parkedCount() >= MAX_SLOTS; }
