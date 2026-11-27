// perturbare.h - perturbatie introdusa deliberat pentru testarea comparativa
// Se aplica peste valoarea citita numai cand TEST_PERTURBARE = 1.
#pragma once
#include <stdint.h>

void perturbare_init(uint16_t amplitudine_zgomot, uint16_t perioada_impuls,
                     uint16_t cod_maxim);

// Intoarce valoarea perturbata.
// *impuls = 1 daca esantionul curent a primit un impuls.
uint16_t perturbare_aplica(uint16_t valoare, uint8_t *impuls);
