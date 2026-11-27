// mesaje.h - impachetarea masuratorilor si evenimentelor in text JSON
// Componenta nu depinde de retea; intoarce lungimea mesajului sau 0 la eroare.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "tipuri.h"

const char *mesaje_nume_eveniment(TipEveniment tip);

size_t mesaje_telemetrie(char *buffer, size_t dimensiune, const char *id,
                         const DateComune *d, int32_t rssi,
                         uint32_t evenimente_in_coada);

size_t mesaje_eveniment(char *buffer, size_t dimensiune, const char *id,
                        const Eveniment *ev, uint32_t t_publicare_ms);
