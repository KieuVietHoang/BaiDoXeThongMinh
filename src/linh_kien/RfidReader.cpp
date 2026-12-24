#include "RfidReader.h"

RfidReader::RfidReader(uint8_t ssPin, uint8_t rstPin) : _ss(ssPin), _mfrc(ssPin, rstPin) {}

void RfidReader::deselect() {
  pinMode(_ss, OUTPUT);
  digitalWrite(_ss, HIGH);
}

void RfidReader::begin() {
  SPI.begin();          // goi nhieu lan khong sao
  _mfrc.PCD_Init();
}

bool RfidReader::isConnected() {
  byte v = _mfrc.PCD_ReadRegister(MFRC522::VersionReg);
  return v != 0x00 && v != 0xFF;   // khong cam module -> doc ra 0x00 hoac 0xFF
}

bool RfidReader::readCard(String &uidOut) {
  if (!_mfrc.PICC_IsNewCardPresent()) return false;
  if (!_mfrc.PICC_ReadCardSerial())   return false;

  uidOut = "";
  for (byte i = 0; i < _mfrc.uid.size; i++) {
    if (_mfrc.uid.uidByte[i] < 0x10) uidOut += "0";
    uidOut += String(_mfrc.uid.uidByte[i], HEX);
  }
  uidOut.toUpperCase();
  _mfrc.PICC_HaltA();
  _mfrc.PCD_StopCrypto1();
  return true;
}
