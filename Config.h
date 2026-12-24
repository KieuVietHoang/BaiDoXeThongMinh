// ===== Config.h =====
// Cau hinh chan va thong so chung cho he thong Bai do xe thong minh.
// Sua chan o day neu mach that cua ban noi khac.
//
// He thong co 2 cong: CONG VAO va CONG RA, moi cong gom
//   1 dau doc RFID RC522 + 1 servo barie + 1 cam bien FC-51.
// Neu chi cam 1 dau doc (cong vao), code tu nhan biet va chay
// che do 1 cong: quet lan 1 = vao, quet lan 2 = ra.
#pragma once
#include <Arduino.h>

// --- SPI dung chung cho ca 2 RC522: SCK=13, MOSI=11, MISO=12 (co dinh tren UNO)
const uint8_t PIN_RFID_RST      = 9;    // RST dung chung cho 2 dau doc

// --- CONG VAO ---
const uint8_t PIN_RFID_SS_IN    = 10;   // SDA cua RC522 cong vao
const uint8_t PIN_SERVO_IN      = 3;
const uint8_t PIN_IR_IN         = 4;

// --- CONG RA ---
const bool    ENABLE_EXIT_GATE  = true; // false = ep chay 1 cong
const uint8_t PIN_RFID_SS_OUT   = 8;    // SDA cua RC522 cong ra
const uint8_t PIN_SERVO_OUT     = 5;
const uint8_t PIN_IR_OUT        = 2;

// --- Man hinh I2C: SDA=A4, SCL=A5 ---
// Chon loai man hinh: 1 = OLED 0.96" SSD1306 128x64, 0 = LCD 16x2 I2C
#define USE_OLED 1

const uint8_t OLED_I2C_ADDR = 0x3C;   // OLED 0.96" thuong la 0x3C (it khi 0x3D)
const uint8_t LCD_I2C_ADDR  = 0x27;   // LCD: co the la 0x3F tuy module
const uint8_t LCD_COLS      = 16;
const uint8_t LCD_ROWS      = 2;

// --- Servo barie ---
const uint8_t SERVO_CLOSED  = 0;      // goc dong
const uint8_t SERVO_OPEN    = 90;     // goc mo

// --- Den bao (dung chung) ---
const uint8_t PIN_LED_GREEN = 6;
const uint8_t PIN_LED_RED   = 7;

// --- Thong so bai xe ---
const uint8_t  MAX_SLOTS        = 4;       // so cho do toi da
const uint8_t  MAX_CARDS        = 10;      // so the toi da quan ly
const uint32_t BARRIER_TIMEOUT  = 5000;    // ms: tu dong dong neu xe khong qua
const uint32_t FEE_PER_HOUR     = 5000;    // VND / gio (lam tron len)
