// ===== ParkingController.h =====  LOP DIEU KHIEN (control)
// Dieu phoi cac use case:
//   UC1 Xe vao bai         -> handleEntry()
//   UC2 Xe ra bai          -> handleExit()
//   UC3 Dong barie tu dong -> updateBarriers()
//   UC4 Dieu khien tu PC (thu cong/tu dong, mo/dong cong, them/xoa the) -> handleCommand()
// Ho tro 2 cong (vao + ra). Neu dau doc cong ra khong cam,
// tu chuyen sang 1 cong: quet lan 1 = vao, lan 2 = ra.
#pragma once
#include "../../Config.h"
#include "../linh_kien/Gate.h"
#include "../linh_kien/Indicator.h"
#include "../linh_kien/Display.h"
#include "../thuc_the/CardManager.h"
#include "../nghiep_vu/FeeCalculator.h"
#include "../nghiep_vu/PcLink.h"

enum class Mode { AUTO, MANUAL };

class ParkingController {
public:
  ParkingController(Gate &entryGate, Gate &exitGate, Indicator &led, Display &lcd,
                    CardManager &cards, FeeCalculator &fee, PcLink &pc);
  void begin();
  void loop();
private:
  void onCardScanned(Gate &gate, const String &uid);
  void handleEntry(Gate &gate, ParkingCard &card);
  void handleExit(Gate &gate, ParkingCard &card);
  void deny(const String &uid, const String &reason);
  void updateBarriers();
  void handleCommand(const String &cmd);
  Gate &gateFor(GateRole role);
  void backToIdle();

  Gate          *_gates[2];
  uint8_t        _gateCount;    // 1 hoac 2 cong dang hoat dong
  Indicator     &_led;
  Display       &_lcd;
  CardManager   &_cards;
  FeeCalculator &_fee;
  PcLink        &_pc;
  Mode           _mode;
  uint32_t       _msgUntil;     // thoi diem quay lai man hinh chao
};
