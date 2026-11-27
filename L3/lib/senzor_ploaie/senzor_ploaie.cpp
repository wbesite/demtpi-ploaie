// senzor_ploaie.cpp - implementarea citirii brute prin ADC1
#include <Arduino.h>
#include "senzor_ploaie.h"

static uint8_t pin_senzor = 0;   // starea interna: pinul configurat

void senzor_init(uint8_t pin, uint8_t biti)
{
    pin_senzor = pin;
    analogReadResolution(biti);              // 12 biti: 0...4095
    analogSetPinAttenuation(pin, ADC_11db);  // domeniu util 150...2450 mV
}

uint16_t senzor_citire_bruta(void)
{
    return (uint16_t)analogRead(pin_senzor);
}
