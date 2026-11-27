// timer_esantionare.h - timer hardware care semnalizeaza momentul esantionarii
// Rutina de intrerupere da un semafor binar cu xSemaphoreGiveFromISR().
#pragma once
#include <Arduino.h>

// Porneste timerul cu perioada data; la fiecare perioada se da semaforul.
// *ticuri_pierdute creste daca semaforul nu fusese preluat de task.
void timer_esantionare_init(SemaphoreHandle_t semafor, uint32_t perioada_ms,
                            volatile uint32_t *ticuri_pierdute);
