// perturbare.cpp - zgomot uniform pseudoaleator
//                  + impulsuri izolate alternante (0 / maxim)
#include "perturbare.h"

static uint16_t amplitudine = 0;
static uint16_t perioada = 0;
static uint16_t cod_max = 4095;
static uint32_t contor = 0;
static uint32_t stare_lcg = 2026u;   // generator congruential liniar, reproductibil
static uint8_t semn_impuls = 0;

void perturbare_init(uint16_t amplitudine_zgomot, uint16_t perioada_impuls,
                     uint16_t cod_maxim)
{
    amplitudine = amplitudine_zgomot;
    perioada = perioada_impuls;
    cod_max = cod_maxim;
}

static int32_t zgomot_uniform(void)
{
    stare_lcg = stare_lcg * 1664525u + 1013904223u;
    // valoare in intervalul [-amplitudine, +amplitudine]
    return (int32_t)((stare_lcg >> 16) % (2u * amplitudine + 1u))
           - (int32_t)amplitudine;
}

uint16_t perturbare_aplica(uint16_t valoare, uint8_t *impuls)
{
    contor++;
    *impuls = 0;
    if (perioada != 0 && (contor % perioada) == 0)
    {
        *impuls = 1;
        semn_impuls ^= 1;   // alternativ "sare" (maxim) si "piper" (0)
        return semn_impuls ? cod_max : 0;
    }
    int32_t v = (int32_t)valoare + zgomot_uniform();
    if (v < 0)
        v = 0;
    if (v > (int32_t)cod_max)
        v = cod_max;
    return (uint16_t)v;
}
