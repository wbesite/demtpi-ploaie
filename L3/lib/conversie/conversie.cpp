// conversie.cpp - functia de transfer ADC + divizor
#include "conversie.h"

static float c_raw1 = 0.0f, c_u1 = 0.0f, c_raw2 = 4095.0f, c_u2 = 3300.0f;

void conversie_init(float raw1, float u1_mv, float raw2, float u2_mv)
{
    c_raw1 = raw1;
    c_u1 = u1_mv;
    c_raw2 = raw2;
    c_u2 = u2_mv;
}

float conversie_raw_in_mv(float raw)
{
    return c_u1 + (raw - c_raw1) * (c_u2 - c_u1) / (c_raw2 - c_raw1);
}

uint16_t conversie_mv_in_raw(float u_mv)
{
    float raw = c_raw1 + (u_mv - c_u1) * (c_raw2 - c_raw1) / (c_u2 - c_u1);
    return (uint16_t)(raw + 0.5f);
}

float conversie_mv_in_rx_kohm(float u_mv, float vcc_mv, float r0_kohm)
{
    // dupa saturare U <= 2450 mV < VCC, deci numitorul este pozitiv
    return r0_kohm * u_mv / (vcc_mv - u_mv);
}
