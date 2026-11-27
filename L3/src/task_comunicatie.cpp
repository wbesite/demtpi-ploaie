// task_comunicatie.cpp - publicarea periodica prin MQTT, cu reconectare
// Temporizat independent cu vTaskDelayUntil(); nu blocheaza celelalte task-uri.
#include <Arduino.h>
#include "taskuri.h"
#include "config.h"
#include "tipuri.h"
#include "date_partajate.h"
#include "mesaje.h"
#include "conexiune_wifi.h"
#include "client_mqtt.h"

static char mesaj[DIMENSIUNE_MESAJ];

// Citeste ultima valoare (protejat prin mutex) si o publica
static void publica_telemetrie(void)
{
    DateComune d;
    if (!date_partajate_citeste(&d, TIMEOUT_MUTEX_MS))
    {
        statistici.mutex_ocupat_comunicatie++;
        return;
    }
    if (!d.valida)
        return;
    size_t n = mesaje_telemetrie(mesaj, sizeof(mesaj), ID_USE_CASE, &d,
                                 wifi_rssi(),
                                 uxQueueMessagesWaiting(coada_evenimente));
    if (n > 0 && mqtt_publica(TOPIC_TELEMETRIE, mesaj, n))
    {
        statistici.publicari_reusite++;
        printf("[COM] telemetrie %s\n", mesaj);
    }
    else
        statistici.publicari_esuate++;
}

// Goleste coada de evenimente; un eveniment nepublicat revine in fata cozii
static void publica_evenimente(void)
{
    for (int i = 0; i < EVENIMENTE_PE_CICLU; i++)
    {
        Eveniment ev;
        if (xQueueReceive(coada_evenimente, &ev, 0) != pdTRUE)
            return;                               // coada este goala
        uint32_t acum = (uint32_t)(esp_timer_get_time() / 1000ULL);
        size_t n = mesaje_eveniment(mesaj, sizeof(mesaj), ID_USE_CASE, &ev,
                                    acum);
        if (n > 0 && mqtt_publica(TOPIC_EVENIMENTE, mesaj, n))
        {
            statistici.publicari_reusite++;
            printf("[COM] eveniment publicat dupa %lu ms: %s\n",
                   (unsigned long)(acum - ev.t_ms), mesaj);
        }
        else
        {
            statistici.publicari_esuate++;
            xQueueSendToFront(coada_evenimente, &ev, 0);
            return;                               // se reincearca la ciclul urmator
        }
    }
}

static void afiseaza_diagnostic(void)
{
    printf("[SIS] stiva libera, octeti: achizitie=%u aplicatie=%u "
           "comunicatie=%u | heap liber=%lu\n",
           (unsigned)uxTaskGetStackHighWaterMark(handle_achizitie),
           (unsigned)uxTaskGetStackHighWaterMark(handle_aplicatie),
           (unsigned)uxTaskGetStackHighWaterMark(handle_comunicatie),
           (unsigned long)ESP.getFreeHeap());
    printf("[SIS] ticuri pierdute=%lu timeout semafor=%lu mas. pierdute=%lu "
           "ev. suprascrise=%lu mutex ocupat=%lu/%lu/%lu\n",
           (unsigned long)statistici.ticuri_pierdute,
           (unsigned long)statistici.timeout_semafor,
           (unsigned long)statistici.masuratori_pierdute,
           (unsigned long)statistici.evenimente_suprascrise,
           (unsigned long)statistici.mutex_ocupat_achizitie,
           (unsigned long)statistici.mutex_ocupat_aplicatie,
           (unsigned long)statistici.mutex_ocupat_comunicatie);
    printf("[SIS] publicari reusite=%lu esuate=%lu reconectari wifi=%lu "
           "mqtt=%lu\n",
           (unsigned long)statistici.publicari_reusite,
           (unsigned long)statistici.publicari_esuate,
           (unsigned long)statistici.reconectari_wifi,
           (unsigned long)statistici.reconectari_mqtt);
}

void task_comunicatie(void *param)
{
    (void)param;
    const TickType_t perioada = pdMS_TO_TICKS(PERIOADA_PUBLICARE_MS);
    TickType_t ultima_trezire = xTaskGetTickCount();
    uint32_t ultim_diagnostic = 0;
    for (;;)
    {
        vTaskDelayUntil(&ultima_trezire, perioada);
        uint32_t acum = millis();

        bool wifi_ok = wifi_asigura_conexiune(acum);
        bool mqtt_ok = wifi_ok && mqtt_asigura_conexiune(acum);
        if (mqtt_ok)
        {
            publica_telemetrie();
            publica_evenimente();
        }
        else
            printf("[COM] fara conexiune (wifi=%s, mqtt=%s), "
                   "evenimente retinute: %u\n",
                   wifi_ok ? "da" : "nu", mqtt_ok ? "da" : "nu",
                   (unsigned)uxQueueMessagesWaiting(coada_evenimente));

        if (acum - ultim_diagnostic >= PERIOADA_DIAGNOSTIC_MS)
        {
            ultim_diagnostic = acum;
            afiseaza_diagnostic();
        }
    }
}
