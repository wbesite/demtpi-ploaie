// filtru_median.h - filtru median pe fereastra alunecatoare de N esantioane
// Elimina valorile aberante izolate (zgomot impulsionar "sare si piper").
#pragma once
#include <stdint.h>

template <uint8_t N>
class FiltruMedian
{
    static_assert(N % 2 == 1, "Fereastra filtrului median trebuie sa fie impara");
    static_assert(N >= 3, "Fereastra filtrului median trebuie sa fie minim 3");

public:
    FiltruMedian() : pozitie(0), umplere(0) {}

    // Adauga un esantion nou si intoarce mediana ferestrei curente.
    uint16_t actualizare(uint16_t x)
    {
        tampon[pozitie] = x;
        pozitie = (uint8_t)((pozitie + 1) % N);
        if (umplere < N)
            umplere++;

        // copie sortata prin insertie (fereastra mica, cost redus)
        uint16_t sortat[N];
        for (uint8_t i = 0; i < umplere; i++)
        {
            uint16_t v = tampon[i];
            int8_t j = (int8_t)i - 1;
            while (j >= 0 && sortat[j] > v)
            {
                sortat[j + 1] = sortat[j];
                j--;
            }
            sortat[j + 1] = v;
        }
        // pana la umplerea ferestrei se foloseste mediana esantioanelor disponibile
        return sortat[umplere / 2];
    }

private:
    uint16_t tampon[N];   // starea interna: ultimele N esantioane
    uint8_t pozitie;      // indexul urmatoarei scrieri (buffer circular)
    uint8_t umplere;      // numarul de esantioane valide din tampon
};
