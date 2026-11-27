// conexiune_wifi.h - conectarea si reconectarea Wi-Fi, fara blocare
#pragma once
#include <stdint.h>

// Configureaza modul statie si lanseaza prima conectare.
void wifi_init(const char *ssid, const char *parola, uint32_t pauza_ms);

// Verifica legatura; daca lipseste, relanseaza conectarea cel mult o data
// la pauza_ms. Nu asteapta rezultatul. Intoarce true daca exista legatura.
bool wifi_asigura_conexiune(uint32_t acum_ms);

int32_t wifi_rssi(void);
