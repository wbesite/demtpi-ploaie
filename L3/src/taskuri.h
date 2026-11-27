// taskuri.h - obiectele FreeRTOS comune si functiile celor trei task-uri
#pragma once
#include <Arduino.h>

// Obiecte de sincronizare create in setup()
extern SemaphoreHandle_t semafor_esantionare;  // timer ISR -> achizitie
extern QueueHandle_t coada_masuratori;         // achizitie -> aplicatie
extern QueueHandle_t coada_evenimente;         // aplicatie -> comunicatie

// Handle-uri folosite la diagnosticul stivelor
extern TaskHandle_t handle_achizitie;
extern TaskHandle_t handle_aplicatie;
extern TaskHandle_t handle_comunicatie;

void achizitie_init(void);                // ADC, calibrare, limite de saturare
void task_achizitie(void *param);
void task_aplicatie(void *param);
void task_comunicatie(void *param);
