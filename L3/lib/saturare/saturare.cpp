// saturare.cpp - echivalentul numeric al diodei Zener
#include "saturare.h"

uint16_t saturare(uint16_t valoare, uint16_t min, uint16_t max)
{
    if (valoare > max)
        return max;
    if (valoare < min)
        return min;
    return valoare;
}
