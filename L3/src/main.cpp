// main.cpp - L3: comunicarea informatiei catre exterior
// Platforma: ESP32, framework Arduino, FreeRTOS, MQTT (PubSubClient)
// Timer ISR -> semafor -> achizitie -> coada -> aplicatie -> coada
//           -> comunicatie -> MQTT -> Wi-Fi -> broker
// Achizitie -> date partajate + mutex -> comunicatie (telemetrie periodica)
#include <Arduino.h>
#include "config.h"
#include "secrets.h"
#include "tipuri.h"
#include "taskuri.h"
#include "date_partajate.h"
#include "timer_esantionare.h"
#include "conexiune_wifi.h"
#include "client_mqtt.h"

Statistici statistici = {};

SemaphoreHandle_t semafor_esantionare = NULL;
QueueHandle_t coada_masuratori = NULL;
QueueHandle_t coada_evenimente = NULL;
TaskHandle_t handle_achizitie = NULL;
TaskHandle_t handle_aplicatie = NULL;
TaskHandle_t handle_comunicatie = NULL;

// O eroare la initializare opreste aplicatia cu un mesaj explicit
static void verifica(bool conditie, const char *mesaj)
{
    if (conditie)
        return;
    printf("[EROARE] %s\n", mesaj);
    for (;;)
        delay(1000);
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    printf("\nL3 - detector de ploaie: FreeRTOS multitask + MQTT\n");
    printf("Topicuri: %s, %s\n", TOPIC_TELEMETRIE, TOPIC_EVENIMENTE);

    achizitie_init();

    // obiectele de sincronizare, create inaintea task-urilor
    semafor_esantionare = xSemaphoreCreateBinary();
    coada_masuratori = xQueueCreate(LUNGIME_COADA_MASURATORI,
                                    sizeof(Masuratoare));
    coada_evenimente = xQueueCreate(LUNGIME_COADA_EVENIMENTE,
                                    sizeof(Eveniment));
    verifica(semafor_esantionare != NULL, "semaforul nu a fost creat");
    verifica(coada_masuratori != NULL, "coada de masuratori nu a fost creata");
    verifica(coada_evenimente != NULL, "coada de evenimente nu a fost creata");
    verifica(date_partajate_init(), "mutex-ul nu a fost creat");

    wifi_init(WIFI_SSID, WIFI_PAROLA, PAUZA_RECONECTARE_WIFI_MS);
    mqtt_init(MQTT_BROKER, MQTT_PORT, ID_USE_CASE, TOPIC_STARE,
              PAUZA_RECONECTARE_MQTT_MS);
    printf("Client MQTT: %s, broker %s:%d\n", mqtt_id_client(), MQTT_BROKER,
           MQTT_PORT);

    verifica(xTaskCreatePinnedToCore(task_achizitie, "achizitie",
                                     STIVA_ACHIZITIE, NULL, PRIORITATE_ACHIZITIE,
                                     &handle_achizitie, NUCLEU_TASKURI) == pdPASS,
             "task-ul de achizitie nu a fost creat");
    verifica(xTaskCreatePinnedToCore(task_aplicatie, "aplicatie",
                                     STIVA_APLICATIE, NULL, PRIORITATE_APLICATIE,
                                     &handle_aplicatie, NUCLEU_TASKURI) == pdPASS,
             "task-ul de aplicatie nu a fost creat");
    verifica(xTaskCreatePinnedToCore(task_comunicatie, "comunicatie",
                                     STIVA_COMUNICATIE, NULL,
                                     PRIORITATE_COMUNICATIE, &handle_comunicatie,
                                     NUCLEU_TASKURI) == pdPASS,
             "task-ul de comunicatie nu a fost creat");

    // timerul porneste ultimul, cand task-ul de achizitie asteapta semaforul
    timer_esantionare_init(semafor_esantionare, PERIOADA_ESANTIONARE_MS,
                           &statistici.ticuri_pierdute);
}

void loop()
{
    vTaskDelete(NULL);   // toata activitatea se desfasoara in cele trei task-uri
}
