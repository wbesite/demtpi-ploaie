// senzor_ploaie.h - citirea bruta a senzorului de ploaie (iesirea AO)
#pragma once
#include <stdint.h>

// Configureaza pinul analogic: rezolutia ADC si atenuarea de 11 dB.
void senzor_init(uint8_t pin, uint8_t biti);

// Intoarce valoarea bruta citita de ADC (0...2^biti - 1), fara nicio prelucrare.
uint16_t senzor_citire_bruta(void);
