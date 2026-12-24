// ===== PcLink.h =====  CHUC NANG: giao tiep voi phan mem tren may tinh
// Giao thuc Serial 9600, moi lenh 1 dong:
//   Arduino -> PC : IN:<uid>  OUT:<uid>:<phut>:<tien>  DENY:<uid>  FULL  COUNT:<so xe>
//   PC -> Arduino : MODE:AUTO | MODE:MANUAL | OPEN | CLOSE | ADD:<uid> | DEL:<uid>
#pragma once
#include <Arduino.h>

class PcLink {
public:
  void begin(uint32_t baud = 9600);
  bool readCommand(String &cmdOut);   // true neu nhan du 1 dong
  void send(const String &msg);
private:
  String _buffer;
};
