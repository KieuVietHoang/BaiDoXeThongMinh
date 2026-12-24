#include "PcLink.h"

void PcLink::begin(uint32_t baud) { Serial.begin(baud); }

bool PcLink::readCommand(String &cmdOut) {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (_buffer.length() == 0) continue;
      cmdOut = _buffer;
      cmdOut.trim();
      _buffer = "";
      return true;
    }
    if (_buffer.length() < 40) _buffer += c;
  }
  return false;
}

void PcLink::send(const String &msg) { Serial.println(msg); }
