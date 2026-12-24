// =====================================================================
//  BAI DO XE THONG MINH - Arduino UNO
//  Linh kien: 2 x RFID RC522 (vao/ra), OLED 0.96" I2C (hoac LCD 16x2 I2C),
//             2 x Servo SG90,
//             2 x cam bien FC-51, LED xanh, LED do.
//  Chi co 1 RC522? Cu cam vao cong VAO, code tu chay che do 1 cong.
//  Thu vien can cai (Library Manager): MFRC522, Servo, va
//    - SSD1306Ascii (Bill Greiman)  neu dung OLED  (USE_OLED 1 trong Config.h)
//    - LiquidCrystal I2C            neu dung LCD   (USE_OLED 0)
//
//  Cau truc theo OOAD:
//   - Lop linh kien (boundary): RfidReader, Barrier, CarSensor, Indicator,
//                               Display <- LcdDisplay | OledDisplay, PcLink
//   - Cum linh kien           : Gate (RFID + servo + IR cua 1 cong)
//   - Lop thuc the (entity)   : ParkingCard, CardManager
//   - Lop nghiep vu           : FeeCalculator
//   - Lop dieu khien (control): ParkingController
// =====================================================================
#include "Config.h"
#include "src/dieu_khien/ParkingController.h"
#if USE_OLED
  #include "src/linh_kien/OledDisplay.h"
#else
  #include "src/linh_kien/LcdDisplay.h"
#endif

// ---- Hai cong: moi cong = RC522 + servo + FC-51 ----
Gate entryGate("VAO", GateRole::ENTRY, PIN_RFID_SS_IN,  PIN_RFID_RST,
               PIN_SERVO_IN,  PIN_IR_IN,  SERVO_CLOSED, SERVO_OPEN);
Gate exitGate ("RA",  GateRole::EXIT,  PIN_RFID_SS_OUT, PIN_RFID_RST,
               PIN_SERVO_OUT, PIN_IR_OUT, SERVO_CLOSED, SERVO_OPEN);

// ---- Linh kien dung chung ----
Indicator     led(PIN_LED_GREEN, PIN_LED_RED);
#if USE_OLED
OledDisplay   screen(OLED_I2C_ADDR);
#else
LcdDisplay    screen(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);
#endif
PcLink        pc;

// ---- Doi tuong nghiep vu ----
CardManager   cards;
FeeCalculator fee(FEE_PER_HOUR);

ParkingController controller(entryGate, exitGate, led, screen, cards, fee, pc);

void setup() {
  // Dang ky san cac the hop le (thay bang UID that, xem tren Serial Monitor)
  cards.registerCard("A1B2C3D4");
  cards.registerCard("11223344");

  controller.begin();
}

void loop() {
  controller.loop();
}
