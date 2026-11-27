// filtru_mediere.h - medie aritmetica simpla pe fereastra alunecatoare de N valori
// Atenueaza zgomotul rezidual de inalta frecventa ramas dupa filtrul median.
#pragma once
#include <stdint.h>

template <uint8_t N>
class FiltruMediere
{
    static_assert(N >= 2, "Fereastra filtrului de mediere trebuie sa fie minim 2");

public:
    FiltruMediere() : pozitie(0), umplere(0), suma(0) {}

    // Adauga o valoare noua si intoarce media ferestrei curente.
    float actualizare(uint16_t x)
    {
        if (umplere == N)
            suma -= tampon[pozitie];   // iese cea mai veche valoare
        else
            umplere++;
        tampon[pozitie] = x;
        suma += x;
        pozitie = (uint8_t)((pozitie + 1) % N);
        return (float)suma / (float)umplere;
    }

private:
    uint16_t tampon[N];   // starea interna: ultimele N valori
    uint8_t pozitie;
    uint8_t umplere;
    uint32_t suma;        // suma curenta, actualizata incremental
};
