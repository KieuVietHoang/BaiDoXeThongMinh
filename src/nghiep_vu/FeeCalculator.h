// ===== FeeCalculator.h =====  CHUC NANG: tinh tien gui xe
// Quy tac: lam tron len theo gio, toi thieu 1 gio.
#pragma once
#include <Arduino.h>

class FeeCalculator {
public:
  explicit FeeCalculator(uint32_t feePerHour);
  uint32_t minutes(uint32_t durationMs) const;
  uint32_t calculate(uint32_t durationMs) const;
private:
  uint32_t _feePerHour;
};
