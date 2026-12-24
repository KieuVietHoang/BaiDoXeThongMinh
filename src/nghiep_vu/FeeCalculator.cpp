#include "FeeCalculator.h"

FeeCalculator::FeeCalculator(uint32_t feePerHour) : _feePerHour(feePerHour) {}

uint32_t FeeCalculator::minutes(uint32_t durationMs) const {
  return durationMs / 60000UL;
}

uint32_t FeeCalculator::calculate(uint32_t durationMs) const {
  uint32_t hours = (durationMs + 3599999UL) / 3600000UL;   // lam tron len
  if (hours == 0) hours = 1;
  return hours * _feePerHour;
}
