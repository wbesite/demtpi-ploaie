// client_mqtt.h - conectarea, reconectarea si publicarea MQTT (PubSubClient)
#pragma once
#include <stddef.h>
#include <stdint.h>

// broker, port, prefixul identificatorului de client, topicul de stare
// (mesaj retinut "online", iar "offline" ca testament la deconectare)
void mqtt_init(const char *broker, uint16_t port, const char *prefix_id,
               const char *topic_stare, uint32_t pauza_ms);

// Apelata doar cu Wi-Fi conectat. Intretine sesiunea; daca lipseste,
// incearca reconectarea cel mult o data la pauza_ms. True = sesiune activa.
bool mqtt_asigura_conexiune(uint32_t acum_ms);

// Publica un mesaj cu QoS 0; true daca a fost transmis catre broker.
bool mqtt_publica(const char *topic, const char *mesaj, size_t lungime);

const char *mqtt_id_client(void);
