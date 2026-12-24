#include "ParkingController.h"

ParkingController::ParkingController(Gate &entryGate, Gate &exitGate, Indicator &led,
                                     Display &lcd, CardManager &cards,
                                     FeeCalculator &fee, PcLink &pc)
  : _gates{ &entryGate, &exitGate }, _gateCount(2), _led(led), _lcd(lcd),
    _cards(cards), _fee(fee), _pc(pc), _mode(Mode::AUTO), _msgUntil(0) {}

void ParkingController::begin() {
  _pc.begin();
  _led.begin();
  _lcd.begin();

  // Keo SS cua CA HAI dau doc len cao truoc, tranh 2 module cung tra loi SPI
  _gates[0]->deselectReader();
  _gates[1]->deselectReader();
  _gates[0]->begin();
  _gates[1]->begin();

  if (!_gates[0]->readerOk()) _pc.send("ERR:READER_IN");

  // Tu nhan biet so cong
  if (ENABLE_EXIT_GATE && _gates[1]->readerOk()) {
    _gateCount = 2;
    _gates[0]->setRole(GateRole::ENTRY);
    _gates[1]->setRole(GateRole::EXIT);
  } else {
    _gateCount = 1;
    _gates[0]->setRole(GateRole::BOTH);
  }
  _pc.send("READY:GATES=" + String(_gateCount));
  _lcd.showMessage("BAI DO XE TM", String(_gateCount) + " cong");
  delay(1000);
  backToIdle();
}

void ParkingController::loop() {
  for (uint8_t i = 0; i < _gateCount; i++) _gates[i]->update();

  if (_mode == Mode::AUTO) {
    String uid;
    for (uint8_t i = 0; i < _gateCount; i++)
      if (_gates[i]->readCard(uid)) onCardScanned(*_gates[i], uid);
  }

  String cmd;
  if (_pc.readCommand(cmd)) handleCommand(cmd);

  updateBarriers();

  bool anyOpen = false;
  for (uint8_t i = 0; i < _gateCount; i++) anyOpen |= _gates[i]->isOpen();
  if (_msgUntil && millis() > _msgUntil && !anyOpen) backToIdle();
}

// ---------- Quet the: quyet dinh vao hay ra theo vai tro cong ----------
void ParkingController::onCardScanned(Gate &gate, const String &uid) {
  ParkingCard *card = _cards.find(uid);
  if (card == nullptr) { deny(uid, "The khong hop le"); return; }

  switch (gate.role()) {
    case GateRole::ENTRY:
      if (card->isParked) deny(uid, "Xe da trong bai");
      else                handleEntry(gate, *card);
      break;
    case GateRole::EXIT:
      if (!card->isParked) deny(uid, "Xe chua vao bai");
      else                 handleExit(gate, *card);
      break;
    case GateRole::BOTH:
      if (card->isParked) handleExit(gate, *card);
      else                handleEntry(gate, *card);
      break;
  }
}

// ---------- UC1: Xe vao bai ----------
void ParkingController::handleEntry(Gate &gate, ParkingCard &card) {
  if (_cards.isFull()) {
    deny(card.uid, "Bai xe da day");
    _pc.send("FULL");
    return;
  }
  _cards.checkIn(card);
  _led.showAllowed();
  _lcd.showMessage("MOI XE VAO", "Trong: " + String(_cards.freeSlots()));
  gate.open();
  _pc.send("IN:" + card.uid);
  _pc.send("COUNT:" + String(_cards.parkedCount()));
}

// ---------- UC2: Xe ra bai ----------
void ParkingController::handleExit(Gate &gate, ParkingCard &card) {
  uint32_t duration = _cards.checkOut(card);
  uint32_t mins = _fee.minutes(duration);
  uint32_t cost = _fee.calculate(duration);
  _led.showAllowed();
  _lcd.showFee(mins, cost);
  gate.open();
  _pc.send("OUT:" + card.uid + ":" + String(mins) + ":" + String(cost));
  _pc.send("COUNT:" + String(_cards.parkedCount()));
}

void ParkingController::deny(const String &uid, const String &reason) {
  _led.showDenied();
  _lcd.showMessage("TU CHOI", reason);
  _pc.send("DENY:" + uid);
  _msgUntil = millis() + 2000;
}

// ---------- UC3: Dong barie khi xe da qua hoac het thoi gian ----------
void ParkingController::updateBarriers() {
  if (_mode != Mode::AUTO) return;
  for (uint8_t i = 0; i < _gateCount; i++) {
    if (_gates[i]->shouldAutoClose(BARRIER_TIMEOUT)) {
      _gates[i]->close();
      _msgUntil = millis() + 1500;
    }
  }
}

// Che do 1 cong: ca "IN" va "OUT" deu la cong so 1
Gate &ParkingController::gateFor(GateRole role) {
  if (_gateCount == 2 && role == GateRole::EXIT) return *_gates[1];
  return *_gates[0];
}

// ---------- UC4: Lenh tu phan mem may tinh ----------
void ParkingController::handleCommand(const String &cmd) {
  if (cmd == "MODE:AUTO")        { _mode = Mode::AUTO;   _pc.send("OK:AUTO"); }
  else if (cmd == "MODE:MANUAL") { _mode = Mode::MANUAL; _pc.send("OK:MANUAL"); }
  else if (cmd == "OPEN:IN")     { gateFor(GateRole::ENTRY).open(); _led.showAllowed(); _pc.send("OK:OPEN:IN"); }
  else if (cmd == "OPEN:OUT")    { gateFor(GateRole::EXIT).open();  _led.showAllowed(); _pc.send("OK:OPEN:OUT"); }
  else if (cmd == "CLOSE:IN")    { gateFor(GateRole::ENTRY).close(); _msgUntil = millis() + 500; _pc.send("OK:CLOSE:IN"); }
  else if (cmd == "CLOSE:OUT")   { gateFor(GateRole::EXIT).close();  _msgUntil = millis() + 500; _pc.send("OK:CLOSE:OUT"); }
  else if (cmd.startsWith("ADD:")) {
    String uid = cmd.substring(4); uid.toUpperCase();
    _pc.send(_cards.registerCard(uid) ? "OK:ADD" : "ERR:ADD");
  }
  else if (cmd.startsWith("DEL:")) {
    String uid = cmd.substring(4); uid.toUpperCase();
    _pc.send(_cards.removeCard(uid) ? "OK:DEL" : "ERR:DEL");
  }
  else if (cmd == "COUNT")       { _pc.send("COUNT:" + String(_cards.parkedCount())); }
  else if (cmd == "GATES")       { _pc.send("GATES:" + String(_gateCount)); }
  else                           { _pc.send("ERR:UNKNOWN"); }
}

void ParkingController::backToIdle() {
  _msgUntil = 0;
  _led.showIdle();
  _lcd.showWelcome(_cards.freeSlots(), MAX_SLOTS);
}
