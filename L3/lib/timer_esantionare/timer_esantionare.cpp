// timer_esantionare.cpp - timer hardware + semafor dat din ISR
#include "timer_esantionare.h"

static SemaphoreHandle_t sem_esantionare = NULL;
static volatile uint32_t *contor_pierdute = NULL;
static hw_timer_t *timer = NULL;

// Rutina de intrerupere: doar semnalizeaza, nu citeste senzorul
static void IRAM_ATTR isr_timer(void)
{
    BaseType_t trezit = pdFALSE;
    if (xSemaphoreGiveFromISR(sem_esantionare, &trezit) != pdTRUE)
        (*contor_pierdute)++;          // task-ul nu a preluat tic-ul anterior
    if (trezit == pdTRUE)
        portYIELD_FROM_ISR();          // comutare imediata la task-ul trezit
}

void timer_esantionare_init(SemaphoreHandle_t semafor, uint32_t perioada_ms,
                            volatile uint32_t *ticuri_pierdute)
{
    sem_esantionare = semafor;
    contor_pierdute = ticuri_pierdute;
    uint64_t perioada_us = (uint64_t)perioada_ms * 1000ULL;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    timer = timerBegin(1000000);                 // 1 MHz: un tic = 1 us
    timerAttachInterrupt(timer, &isr_timer);
    timerAlarm(timer, perioada_us, true, 0);     // reincarcare automata
#else
    timer = timerBegin(0, 80, true);             // 80 MHz / 80 = 1 MHz
    timerAttachInterrupt(timer, &isr_timer, true);
    timerAlarmWrite(timer, perioada_us, true);   // reincarcare automata
    timerAlarmEnable(timer);
#endif
}
