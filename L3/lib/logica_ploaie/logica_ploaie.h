// logica_ploaie.h - detectia inceputului si a opririi ploii cu histerezis
// Componenta nu depinde de FreeRTOS si poate fi testata separat.
#pragma once
#include <stdint.h>

enum RezultatLogica : uint8_t
{
    LOGICA_FARA_SCHIMBARE = 0,
    LOGICA_PLOAIE_INCEPUT,
    LOGICA_PLOAIE_OPRITA
};

class LogicaPloaie
{
public:
    // prag_incepe < prag_oprita; confirmare = masuratori consecutive necesare
    LogicaPloaie(float prag_incepe_kohm, float prag_oprita_kohm,
                 uint8_t confirmare);

    // Prelucreaza o masuratoare si raporteaza schimbarea starii, daca exista.
    RezultatLogica actualizare(float rx_kohm);

    bool ploua(void) const { return stare_ploaie; }

private:
    float prag_incepe;
    float prag_oprita;
    uint8_t confirmare;
    uint8_t contor;       // masuratori consecutive in favoarea schimbarii
    bool stare_ploaie;
};
