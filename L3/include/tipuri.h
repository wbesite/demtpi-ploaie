// tipuri.h - structurile schimbate intre task-uri prin cozi si zona partajata
#pragma once
#include <stdint.h>

// Element al cozii achizitie -> aplicatie: o masuratoare conditionata
struct Masuratoare
{
    uint32_t nr;          // numarul de ordine al esantionului
    uint32_t t_ms;        // marca temporala a citirii, ms de la pornire
    uint16_t raw;         // valoarea bruta a ADC
    float u_mv;           // tensiunea conditionata, mV
    float rx_kohm;        // rezistenta conditionata a placii, kOhm
};

// Tipurile de evenimente detectate de task-ul de aplicatie
enum TipEveniment : uint8_t
{
    EV_PORNIRE = 0,       // dispozitivul a pornit
    EV_PLOAIE_INCEPUT,    // Rx a coborat sub pragul inferior
    EV_PLOAIE_OPRITA,     // Rx a urcat peste pragul superior
    EV_TEST               // eveniment de test pentru politica cozii pline
};

// Element al cozii aplicatie -> comunicatie: un eveniment de transmis
struct Eveniment
{
    uint32_t nr_ev;       // numarul de ordine al evenimentului
    uint32_t t_ms;        // momentul producerii evenimentului
    TipEveniment tip;
    float rx_kohm;        // valoarea care a declansat evenimentul
};

// Zona de date partajata (protejata prin mutex): ultima valoare conditionata
// si starea ploii, citite de task-ul de comunicatie
struct DateComune
{
    uint32_t nr;
    uint32_t t_ms;
    float u_mv;
    float rx_kohm;
    bool valida;          // false pana la prima masuratoare
    bool ploaie;          // starea curenta, scrisa de task-ul de aplicatie
};

// Contoare de diagnostic; fiecare contor este scris de un singur task
struct Statistici
{
    volatile uint32_t ticuri_pierdute;        // ISR: semaforul era deja dat
    volatile uint32_t timeout_semafor;        // achizitie: semafor neprimit
    volatile uint32_t masuratori_pierdute;    // achizitie: coada plina
    volatile uint32_t mutex_ocupat_achizitie; // achizitie: mutex neobtinut
    volatile uint32_t evenimente_suprascrise; // aplicatie: coada plina
    volatile uint32_t mutex_ocupat_aplicatie;
    volatile uint32_t mutex_ocupat_comunicatie;
    volatile uint32_t publicari_reusite;      // comunicatie
    volatile uint32_t publicari_esuate;
    volatile uint32_t reconectari_wifi;
    volatile uint32_t reconectari_mqtt;
};

extern Statistici statistici;
