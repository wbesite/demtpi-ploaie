# L3 – Comunicarea informației către exterior

Aplicația citește senzorul de ploaie la fiecare 100 ms, detectează începutul și oprirea ploii și publică datele prin MQTT. Este organizată în trei task-uri FreeRTOS, legate prin semafor, mutex și cozi.

![Arhitectura internă](docs/arhitectura.png)

## Componente

- placa ESP32 DevKit V1 (ESP-WROOM-32, 30 de pini);
- senzorul de ploaie: placa HL-83 și modulul HL-01 (LM393);
- cablu USB-C pentru alimentare și monitorul serial;
- rețea Wi-Fi de 2,4 GHz cu acces la internet.

## Conectare

| Modul HL-01 | ESP32 | Fir |
|---|---|---|
| VCC | 3V3 | roșu |
| GND | GND | negru |
| AO | D34 (GPIO34, ADC1_CH6) | verde |
| DO | neconectat | – |

![Schema de conectare](docs/schema.png)

## Compilare și încărcare

1. Se deschide folderul `L3` în VS Code, cu extensia PlatformIO instalată.
2. Se copiază `include/secrets_example.h` în `include/secrets.h` și se completează numele și parola rețelei Wi-Fi. Fișierul `secrets.h` este exclus din repository.
3. Se apasă **Build**, apoi **Upload**, apoi **Monitor** (115200 baud).

Proiectul folosește platforma `espressif32@6.9.0` (Arduino-ESP32 2.0.17) și biblioteca `knolleary/PubSubClient@^2.8`.

## Topicuri MQTT

Broker: `broker.hivemq.com:1883`, broker public, fără autentificare și fără criptare.

| Topic | Conținut | Frecvență |
|---|---|---|
| `utm/fcim/si253/cibanu/ploaie/telemetrie` | ultima valoare: `rx_kohm`, `u_v`, `ploaie`, `rssi_dbm`, `ev_in_coada` | la 2 s |
| `utm/fcim/si253/cibanu/ploaie/evenimente` | `PORNIRE`, `PLOAIE_INCEPUT`, `PLOAIE_OPRITA` | la fiecare eveniment |
| `utm/fcim/si253/cibanu/ploaie/stare` | `online` / `offline` (testament MQTT), reținut | la schimbarea conexiunii |

Mesajele se pot urmări cu MQTT Explorer, prin abonare la `utm/fcim/si253/cibanu/ploaie/#`.

## Parametri

Toți parametrii configurabili se află în `include/config.h`: perioade, praguri (20/25 kΩ, cu 10 confirmări), dimensiunile cozilor, timeout-uri, priorități și stive. Pentru funcționare normală, `TEST_PERTURBARE` și `TEST_EVENIMENTE_PERIODICE` trebuie să fie 0.

## Structura

| Folder | Rol |
|---|---|
| `src/` | `main.cpp` și cele trei task-uri: achiziție, aplicație, comunicație |
| `include/` | configurația, tipurile de date, modelul pentru datele Wi-Fi |
| `lib/senzor_ploaie` … `lib/conversie` | lanțul de achiziție și condiționare din L2 |
| `lib/timer_esantionare` | timerul hardware care dă semaforul din întrerupere |
| `lib/date_partajate` | zona partajată protejată prin mutex |
| `lib/logica_ploaie` | detectarea ploii cu histerezis |
| `lib/conexiune_wifi`, `lib/client_mqtt` | conectarea și reconectarea |
| `lib/mesaje` | împachetarea mesajelor JSON |
