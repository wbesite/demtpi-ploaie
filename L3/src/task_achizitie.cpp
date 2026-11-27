// task_achizitie.cpp - achizitia si conditionarea semnalului (lantul din L2)
// Declansat de semaforul dat de timer; scrie zona partajata si coada.
#include "taskuri.h"
#include "config.h"
#include "tipuri.h"
#include "senzor_ploaie.h"
#include "saturare.h"
#include "filtru_median.h"
#include "filtru_mediere.h"
#include "conversie.h"
#include "perturbare.h"
#include "date_partajate.h"

static FiltruMedian<FEREASTRA_MEDIAN> filtru_median;
static FiltruMediere<FEREASTRA_MEDIERE> filtru_mediere;
static uint16_t raw_min = 0;   // limitele de saturare in coduri ADC
static uint16_t raw_max = 0;

void achizitie_init(void)
{
    senzor_init(PIN_SENZOR, ADC_BITI);
    conversie_init(CAL_RAW1, CAL_U1_MV, CAL_RAW2, CAL_U2_MV);
    raw_min = conversie_mv_in_raw(U_MIN_ADC_MV);
    raw_max = conversie_mv_in_raw(U_MAX_ADC_MV);
#if TEST_PERTURBARE
    perturbare_init(PERT_ZGOMOT_COD, PERT_IMPULS_LA, (1u << ADC_BITI) - 1u);
#endif
}

void task_achizitie(void *param)
{
    (void)param;
    uint32_t nr = 0;
    for (;;)
    {
        // 1. asteptarea momentului de esantionare, cu timeout finit
        if (xSemaphoreTake(semafor_esantionare,
                           pdMS_TO_TICKS(TIMEOUT_SEMAFOR_MS)) != pdTRUE)
        {
            statistici.timeout_semafor++;
            continue;
        }

        // 2. citire si conditionare: saturare -> median -> mediere -> Rx
        uint32_t t_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
        uint16_t raw = senzor_citire_bruta();
#if TEST_PERTURBARE
        uint8_t impuls = 0;
        raw = perturbare_aplica(raw, &impuls);
#endif
        uint16_t sat = saturare(raw, raw_min, raw_max);
        uint16_t med = filtru_median.actualizare(sat);
        float medie = filtru_mediere.actualizare(med);
        float u_mv = conversie_raw_in_mv(medie);
        float rx = conversie_mv_in_rx_kohm(u_mv, VCC_DIVIZOR_MV, R0_KOHM);

        Masuratoare m = {nr, t_ms, raw, u_mv, rx};

        // 3. ultima valoare in zona partajata, protejata prin mutex
        if (!date_partajate_scrie_masuratoare(&m, TIMEOUT_MUTEX_MS))
            statistici.mutex_ocupat_achizitie++;

        // 4. masuratoarea in coada catre aplicatie; fara blocare:
        //    la coada plina se pierde masuratoarea noua
        if (xQueueSend(coada_masuratori, &m, 0) != pdTRUE)
            statistici.masuratori_pierdute++;
        nr++;
    }
}
