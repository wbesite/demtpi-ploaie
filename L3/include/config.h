// config.h - parametrii configurabili ai aplicatiei L3
// Detector de ploaie: ESP32 + FreeRTOS (3 task-uri) + MQTT prin Wi-Fi
#pragma once

// ================= Achizitie si conditionare (preluate din L2) =================
// GPIO34 = ADC1_CH6; ADC1 functioneaza si cu Wi-Fi activ
#define PIN_SENZOR              34
#define ADC_BITI                12      // rezolutie ADC: 0...4095
// perioada timerului hardware care da semaforul de esantionare
#define PERIOADA_ESANTIONARE_MS 100

// Domeniul masurabil al ADC1 la atenuarea de 11 dB: 150...2450 mV
#define U_MIN_ADC_MV            150.0f
#define U_MAX_ADC_MV            2450.0f

// Calibrare in doua puncte RAW -> mV (valori ideale, ca in L2)
#define CAL_RAW1                0.0f
#define CAL_U1_MV               0.0f
#define CAL_RAW2                4095.0f
#define CAL_U2_MV               3300.0f

#define FEREASTRA_MEDIAN        5       // N impar: elimina pana la 2 aberatii
#define FEREASTRA_MEDIERE       8       // medie simpla pe ultimele 8 mediane

// Divizorul modulului de ploaie: 10 kOhm spre VCC, placa (Rx) spre GND
#define VCC_DIVIZOR_MV          3300.0f
#define R0_KOHM                 10.0f

// Perturbatia de test din L2 (0 = dezactivata, senzor real)
#define TEST_PERTURBARE         0
#define PERT_ZGOMOT_COD         60
#define PERT_IMPULS_LA          23

// ================= Logica aplicatiei (detectia ploii) =================
// Histerezis: ploaia incepe sub pragul inferior si se opreste peste cel superior
#define PRAG_PLOAIE_INCEPE_KOHM 20.0f
#define PRAG_PLOAIE_OPRITA_KOHM 25.0f
// numarul de masuratori consecutive care confirma schimbarea starii
#define CONFIRMARE_ESANTIOANE   10
// afisarea starii in consola: o linie la fiecare N masuratori (10 = 1 s)
#define AFISARE_LA_FIECARE      10

// ================= Cozi si sincronizare =================
// coada achizitie -> aplicatie: 1 s de masuratori
#define LUNGIME_COADA_MASURATORI  10
// coada aplicatie -> comunicatie: evenimente retinute la deconectare
#define LUNGIME_COADA_EVENIMENTE  16
// timeout-uri finite pentru operatiile blocante
#define TIMEOUT_MUTEX_MS          10
#define TIMEOUT_SEMAFOR_MS        (3 * PERIOADA_ESANTIONARE_MS)
#define TIMEOUT_COADA_MASURATORI_MS (5 * PERIOADA_ESANTIONARE_MS)
// numarul maxim de evenimente publicate intr-un ciclu de comunicatie
#define EVENIMENTE_PE_CICLU       8

// ================= Task-uri: prioritati si stive =================
#define PRIORITATE_ACHIZITIE    3
#define PRIORITATE_APLICATIE    2
#define PRIORITATE_COMUNICATIE  1
#define STIVA_ACHIZITIE         3072
#define STIVA_APLICATIE         3072
#define STIVA_COMUNICATIE       6144
#define NUCLEU_TASKURI          1       // APP_CPU; Wi-Fi ruleaza pe nucleul 0

// ================= Comunicatie =================
#define PERIOADA_PUBLICARE_MS   2000    // telemetrie la fiecare 2 s
// intervalul minim intre doua incercari de reconectare
#define PAUZA_RECONECTARE_WIFI_MS 10000
#define PAUZA_RECONECTARE_MQTT_MS 5000

#define MQTT_BROKER             "broker.hivemq.com"
#define MQTT_PORT               1883
#define ID_USE_CASE             "si253-cibanu-ploaie"
// prefix unic al topicurilor: grupa + student + use case
#define TOPIC_PREFIX            "utm/fcim/si253/cibanu/ploaie"
#define TOPIC_TELEMETRIE        TOPIC_PREFIX "/telemetrie"
#define TOPIC_EVENIMENTE        TOPIC_PREFIX "/evenimente"
#define TOPIC_STARE             TOPIC_PREFIX "/stare"
#define DIMENSIUNE_MESAJ        256     // octeti pentru un mesaj JSON

// Afisarea diagnosticului de sistem (stive, heap, contoare), in ms
#define PERIOADA_DIAGNOSTIC_MS  10000

// Test pentru politica cozii pline: 1 = aplicatia genereaza un eveniment
// TEST la fiecare secunda. 0 = functionare normala.
#define TEST_EVENIMENTE_PERIODICE 0
