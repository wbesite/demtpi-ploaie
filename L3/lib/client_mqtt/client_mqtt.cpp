// client_mqtt.cpp - sesiunea MQTT peste TCP, cu testament (Last Will)
#include <WiFi.h>
#include <PubSubClient.h>
#include "client_mqtt.h"
#include "config.h"
#include "tipuri.h"

static WiFiClient client_tcp;
static PubSubClient client(client_tcp);
static char id_client[48];
static const char *topic_stare_dispozitiv = NULL;
static uint32_t pauza = 5000;
static uint32_t ultima_incercare = 0;
static bool prima_incercare = true;

void mqtt_init(const char *broker, uint16_t port, const char *prefix_id,
               const char *topic_stare, uint32_t pauza_ms)
{
    uint8_t mac[6];
    WiFi.macAddress(mac);
    // identificator unic: prefixul studentului + ultimii 3 octeti ai MAC
    snprintf(id_client, sizeof(id_client), "%s-%02X%02X%02X",
             prefix_id, mac[3], mac[4], mac[5]);
    topic_stare_dispozitiv = topic_stare;
    pauza = pauza_ms;
    client.setServer(broker, port);
    client.setBufferSize(DIMENSIUNE_MESAJ + 64);
    client.setKeepAlive(15);       // broker-ul detecteaza pierderea in ~22 s
    client.setSocketTimeout(5);
}

bool mqtt_asigura_conexiune(uint32_t acum_ms)
{
    if (client.connected())
    {
        client.loop();             // intretine sesiunea (PINGREQ)
        return true;
    }
    if (!prima_incercare && acum_ms - ultima_incercare < pauza)
        return false;
    prima_incercare = false;
    ultima_incercare = acum_ms;
    statistici.reconectari_mqtt++;

    printf("[MQTT] conectare la broker ca %s...\n", id_client);
    // testament: broker-ul publica "offline" daca sesiunea se pierde
    if (client.connect(id_client, topic_stare_dispozitiv, 0, true, "offline"))
    {
        client.publish(topic_stare_dispozitiv, "online", true);
        printf("[MQTT] conectat\n");
        return true;
    }
    printf("[MQTT] esec, cod %d\n", client.state());
    return false;
}

bool mqtt_publica(const char *topic, const char *mesaj, size_t lungime)
{
    return client.publish(topic, (const uint8_t *)mesaj, (unsigned int)lungime,
                          false);
}

const char *mqtt_id_client(void)
{
    return id_client;
}
