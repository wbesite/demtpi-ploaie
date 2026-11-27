// logica_ploaie.cpp - automat cu doua stari, histerezis si confirmare
#include "logica_ploaie.h"

LogicaPloaie::LogicaPloaie(float prag_incepe_kohm, float prag_oprita_kohm,
                           uint8_t confirmare_esantioane)
    : prag_incepe(prag_incepe_kohm), prag_oprita(prag_oprita_kohm),
      confirmare(confirmare_esantioane), contor(0), stare_ploaie(false)
{
}

RezultatLogica LogicaPloaie::actualizare(float rx_kohm)
{
    // placa uda are rezistenta mica; intre praguri starea se pastreaza
    bool cere_schimbare = stare_ploaie ? (rx_kohm > prag_oprita)
                                       : (rx_kohm < prag_incepe);
    if (!cere_schimbare)
    {
        contor = 0;
        return LOGICA_FARA_SCHIMBARE;
    }
    if (++contor < confirmare)
        return LOGICA_FARA_SCHIMBARE;

    contor = 0;
    stare_ploaie = !stare_ploaie;
    return stare_ploaie ? LOGICA_PLOAIE_INCEPUT : LOGICA_PLOAIE_OPRITA;
}
