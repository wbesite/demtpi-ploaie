// conexiune_wifi.cpp - automat simplu: conectat / in curs de reconectare
#include <WiFi.h>
#include "conexiune_wifi.h"
#include "tipuri.h"

static const char *retea = NULL;
static const char *cheie = NULL;
static uint32_t pauza = 5000;
static uint32_t ultima_incercare = 0;
static bool era_conectat = false;

// Explicatia codului de stare intors de WiFi.status()
static const char *descriere_stare(wl_status_t s)
{
    switch (s)
    {
    case WL_NO_SSID_AVAIL:   return "reteaua nu este vizibila";
    case WL_CONNECT_FAILED:  return "conectare refuzata (parola?)";
    case WL_CONNECTION_LOST: return "legatura pierduta";
    case WL_DISCONNECTED:    return "deconectat";
    case WL_IDLE_STATUS:     return "in asteptare";
    default:                 return "alta stare";
    }
}

// Diagnostic la pornire: retelele de 2,4 GHz vazute de placa
static void afiseaza_retele(void)
{
    int n = WiFi.scanNetworks();
    printf("[WIFI] retele vizibile: %d\n", n);
    for (int i = 0; i < n; i++)
        printf("[WIFI]   \"%s\"  RSSI %d dBm  canal %d\n", WiFi.SSID(i).c_str(),
               (int)WiFi.RSSI(i), (int)WiFi.channel(i));
    WiFi.scanDelete();
}

void wifi_init(const char *ssid, const char *parola, uint32_t pauza_ms)
{
    retea = ssid;
    cheie = parola;
    pauza = pauza_ms;
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);    // reconectarea este gestionata explicit
    afiseaza_retele();
    WiFi.begin(retea, cheie);
    ultima_incercare = millis();
    printf("[WIFI] conectare la reteaua \"%s\"...\n", retea);
}

bool wifi_asigura_conexiune(uint32_t acum_ms)
{
    wl_status_t stare = WiFi.status();
    if (stare == WL_CONNECTED)
    {
        if (!era_conectat)
            printf("[WIFI] conectat, IP %s, RSSI %d dBm\n",
                   WiFi.localIP().toString().c_str(), (int)WiFi.RSSI());
        era_conectat = true;
        return true;
    }
    if (era_conectat)
        printf("[WIFI] legatura pierduta\n");
    era_conectat = false;

    if (acum_ms - ultima_incercare >= pauza)
    {
        ultima_incercare = acum_ms;
        statistici.reconectari_wifi++;
        printf("[WIFI] reincercare %lu, stare %d: %s\n",
               (unsigned long)statistici.reconectari_wifi, (int)stare,
               descriere_stare(stare));
        WiFi.disconnect();
        WiFi.begin(retea, cheie);    // rezultatul se verifica la ciclul urmator
    }
    return false;
}

int32_t wifi_rssi(void)
{
    return (int32_t)WiFi.RSSI();
}
