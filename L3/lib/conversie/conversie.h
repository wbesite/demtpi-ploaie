// conversie.h - conversia RAW -> tensiune -> rezistenta senzorului de ploaie
#pragma once
#include <stdint.h>

// Calibrare in doua puncte: U = U1 + (RAW - RAW1) * (U2 - U1) / (RAW2 - RAW1)  [mV]
void conversie_init(float raw1, float u1_mv, float raw2, float u2_mv);
float conversie_raw_in_mv(float raw);

// Inversa calibrarii: codul ADC corespunzator unei tensiuni [mV]
uint16_t conversie_mv_in_raw(float u_mv);

// Divizorul R0-Rx: Rx = R0 * U / (VCC - U)  [kOhm]
float conversie_mv_in_rx_kohm(float u_mv, float vcc_mv, float r0_kohm);
