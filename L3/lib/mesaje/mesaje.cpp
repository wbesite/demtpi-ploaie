// mesaje.cpp - mesaje JSON autodescriptive, cu unitatile in numele campurilor
#include <stdio.h>
#include "mesaje.h"

const char *mesaje_nume_eveniment(TipEveniment tip)
{
    switch (tip)
    {
    case EV_PORNIRE:        return "PORNIRE";
    case EV_PLOAIE_INCEPUT: return "PLOAIE_INCEPUT";
    case EV_PLOAIE_OPRITA:  return "PLOAIE_OPRITA";
    case EV_TEST:           return "TEST";
    }
    return "NECUNOSCUT";
}

// snprintf intoarce lungimea dorita; un mesaj trunchiat este respins
static size_t verifica(int n, size_t dimensiune)
{
    return (n > 0 && (size_t)n < dimensiune) ? (size_t)n : 0;
}

size_t mesaje_telemetrie(char *buffer, size_t dimensiune, const char *id,
                         const DateComune *d, int32_t rssi,
                         uint32_t evenimente_in_coada)
{
    int n = snprintf(buffer, dimensiune,
                     "{\"id\":\"%s\",\"tip\":\"telemetrie\",\"nr\":%lu,"
                     "\"t_ms\":%lu,\"u_v\":%.3f,\"rx_kohm\":%.2f,"
                     "\"ploaie\":%s,\"rssi_dbm\":%ld,\"ev_in_coada\":%lu}",
                     id, (unsigned long)d->nr, (unsigned long)d->t_ms,
                     d->u_mv / 1000.0f, d->rx_kohm, d->ploaie ? "true" : "false",
                     (long)rssi, (unsigned long)evenimente_in_coada);
    return verifica(n, dimensiune);
}

size_t mesaje_eveniment(char *buffer, size_t dimensiune, const char *id,
                        const Eveniment *ev, uint32_t t_publicare_ms)
{
    int n = snprintf(buffer, dimensiune,
                     "{\"id\":\"%s\",\"tip\":\"eveniment\",\"nr_ev\":%lu,"
                     "\"eveniment\":\"%s\",\"t_ms\":%lu,\"rx_kohm\":%.2f,"
                     "\"t_publicare_ms\":%lu}",
                     id, (unsigned long)ev->nr_ev,
                     mesaje_nume_eveniment(ev->tip), (unsigned long)ev->t_ms,
                     ev->rx_kohm, (unsigned long)t_publicare_ms);
    return verifica(n, dimensiune);
}
