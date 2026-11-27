// saturare.h - limitarea valorii brute la domeniul valid al ADC
#pragma once
#include <stdint.h>

// Sub min -> min, peste max -> max, intre limite -> neschimbat.
uint16_t saturare(uint16_t valoare, uint16_t min, uint16_t max);
