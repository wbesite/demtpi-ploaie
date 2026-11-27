// task_aplicatie.cpp - logica use case-ului: detectia ploii cu histerezis
// Consuma coada de masuratori si produce evenimente pentru comunicatie.
#include "taskuri.h"
#include "config.h"
#include "tipuri.h"
#include "logica_ploaie.h"
#include "mesaje.h"
#include "date_partajate.h"

static LogicaPloaie logica(PRAG_PLOAIE_INCEPE_KOHM, PRAG_PLOAIE_OPRITA_KOHM,
                           CONFIRMARE_ESANTIOANE);
static uint32_t nr_eveniment = 0;

// Pune un eveniment in coada. Politica la coada plina: se elimina cel mai
// vechi eveniment, astfel incat se pastreaza starea cea mai recenta.
static void trimite_eveniment(TipEveniment tip, uint32_t t_ms, float rx_kohm)
{
    Eveniment ev = {nr_eveniment++, t_ms, tip, rx_kohm};
    if (xQueueSend(coada_evenimente, &ev, 0) != pdTRUE)
    {
        Eveniment vechi;
        if (xQueueReceive(coada_evenimente, &vechi, 0) == pdTRUE)
        {
            statistici.evenimente_suprascrise++;
            printf("[APL] coada plina: eliminat evenimentul nr_ev=%lu\n",
                   (unsigned long)vechi.nr_ev);
        }
        xQueueSend(coada_evenimente, &ev, 0);
    }
    printf("[APL] eveniment nr_ev=%lu %s, Rx=%.2f kOhm, in coada %u\n",
           (unsigned long)ev.nr_ev, mesaje_nume_eveniment(tip), rx_kohm,
           (unsigned)uxQueueMessagesWaiting(coada_evenimente));
}

void task_aplicatie(void *param)
{
    (void)param;
    trimite_eveniment(EV_PORNIRE, (uint32_t)(esp_timer_get_time() / 1000ULL),
                      0.0f);
    for (;;)
    {
        Masuratoare m;
        if (xQueueReceive(coada_masuratori, &m,
                          pdMS_TO_TICKS(TIMEOUT_COADA_MASURATORI_MS)) != pdTRUE)
        {
            printf("[APL] nicio masuratoare in %d ms\n",
                   TIMEOUT_COADA_MASURATORI_MS);
            continue;
        }

        RezultatLogica r = logica.actualizare(m.rx_kohm);
        if (r != LOGICA_FARA_SCHIMBARE)
        {
            if (!date_partajate_scrie_ploaie(logica.ploua(), TIMEOUT_MUTEX_MS))
                statistici.mutex_ocupat_aplicatie++;
            trimite_eveniment(r == LOGICA_PLOAIE_INCEPUT ? EV_PLOAIE_INCEPUT
                                                         : EV_PLOAIE_OPRITA,
                              m.t_ms, m.rx_kohm);
        }

#if TEST_EVENIMENTE_PERIODICE
        if (m.nr % 10 == 0)               // un eveniment de test pe secunda
            trimite_eveniment(EV_TEST, m.t_ms, m.rx_kohm);
#endif

        if (m.nr % AFISARE_LA_FIECARE == 0)
            printf("[APL] nr=%lu t=%lu ms RAW=%u U=%.3f V Rx=%.2f kOhm "
                   "ploaie=%s coada_mas=%u coada_ev=%u\n",
                   (unsigned long)m.nr, (unsigned long)m.t_ms, m.raw,
                   m.u_mv / 1000.0f, m.rx_kohm, logica.ploua() ? "DA" : "NU",
                   (unsigned)uxQueueMessagesWaiting(coada_masuratori),
                   (unsigned)uxQueueMessagesWaiting(coada_evenimente));
    }
}
