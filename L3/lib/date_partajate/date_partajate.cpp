// date_partajate.cpp - zona partajata accesibila doar prin aceste functii
#include "date_partajate.h"

static SemaphoreHandle_t mutex_date = NULL;
static DateComune date = {0, 0, 0.0f, 0.0f, false, false};

bool date_partajate_init(void)
{
    mutex_date = xSemaphoreCreateMutex();   // mutex cu mostenirea prioritatii
    return mutex_date != NULL;
}

bool date_partajate_scrie_masuratoare(const Masuratoare *m, uint32_t timeout_ms)
{
    if (xSemaphoreTake(mutex_date, pdMS_TO_TICKS(timeout_ms)) != pdTRUE)
        return false;
    // sectiune critica scurta: doar copierea campurilor
    date.nr = m->nr;
    date.t_ms = m->t_ms;
    date.u_mv = m->u_mv;
    date.rx_kohm = m->rx_kohm;
    date.valida = true;
    xSemaphoreGive(mutex_date);
    return true;
}

bool date_partajate_scrie_ploaie(bool ploaie, uint32_t timeout_ms)
{
    if (xSemaphoreTake(mutex_date, pdMS_TO_TICKS(timeout_ms)) != pdTRUE)
        return false;
    date.ploaie = ploaie;
    xSemaphoreGive(mutex_date);
    return true;
}

bool date_partajate_citeste(DateComune *destinatie, uint32_t timeout_ms)
{
    if (xSemaphoreTake(mutex_date, pdMS_TO_TICKS(timeout_ms)) != pdTRUE)
        return false;
    *destinatie = date;                     // copie consistenta
    xSemaphoreGive(mutex_date);
    return true;
}
