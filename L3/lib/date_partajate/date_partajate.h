// date_partajate.h - zona de date partajata, protejata printr-un mutex
// Achizitia scrie ultima masuratoare, aplicatia scrie starea ploii,
// comunicatia citeste o copie consistenta a ambelor.
#pragma once
#include <Arduino.h>
#include "tipuri.h"

// Creeaza mutex-ul. Intoarce false daca nu exista memorie.
bool date_partajate_init(void);

// Fiecare functie intoarce false daca mutex-ul nu a fost obtinut in timeout.
bool date_partajate_scrie_masuratoare(const Masuratoare *m, uint32_t timeout_ms);
bool date_partajate_scrie_ploaie(bool ploaie, uint32_t timeout_ms);
bool date_partajate_citeste(DateComune *destinatie, uint32_t timeout_ms);
