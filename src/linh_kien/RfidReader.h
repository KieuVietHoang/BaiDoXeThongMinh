// ===== RfidReader.h =====  LINH KIEN: module RFID RC522
// Trach nhiem: doc UID cua the, tra ve dang chuoi HEX;
//              kiem tra module co duoc cam hay khong.
#pragma once
#include <SPI.h>
#include <MFRC522.h>

class RfidReader {
public:
  RfidReader(uint8_t ssPin, uint8_t rstPin);
  void deselect();        // keo SS len cao (goi cho MOI dau doc truoc khi begin)
  void begin();
  bool isConnected();     // true neu doc duoc phien ban chip RC522
  // Tra ve true neu co the moi, UID ghi vao uidOut (vd "A1B2C3D4")
  bool readCard(String &uidOut);
private:
  uint8_t _ss;
  MFRC522 _mfrc;
};
