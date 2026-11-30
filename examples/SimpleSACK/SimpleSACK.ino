/***********************************************************************************
*   @author Filipe Ihancis Teixeira (filipeihancist@gmail.com)
*   @brief
*   @warning evitar usar GPIOS 1, 3, 5, 14 e 15, pois pulsam durante boot do ESP
*   recomendacoes: GPIO 25, 26, 27, 32 ou 33
***********************************************************************************/

#include <Arduino.h>
#include "SACK.h"

// GPIO para transmissao do ACK/NACK
constexpr uint8_t PIN_SR1 = 25;

constexpr uint8_t PIN_LED = 2;    // LED interno do ESP32 DevKit

// (ja esta configurado em default os pulsos no padrao MGE)
SACK sender(PIN_SR1, LORA_ACK, LORA_NACK, 150, 150);


void setup()
{
    Serial.begin(115200);
    sender.begin();

    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, HIGH);  // LED aceso = ESP32 bootou e está contando os 4s

    Serial.println("[SACK] Inicializado. Aguardando 4 segundos para enviar ACK...");
    delay(4000);

    //sender.sendACK();
    sender.sendNACK();
    Serial.println("[SACK] Envio concluido.");

    // Pisca 3x rápido no LED confirmando fim do envio
    for (int i = 0; i < 3; ++i) {
        digitalWrite(PIN_LED, HIGH);
        delay(100);
        digitalWrite(PIN_LED, LOW);
        delay(100);
    }
}

void loop()
{
    // Heartbeat lento (1 piscada a cada 2s) prova que não travou nem deu brownout
    digitalWrite(PIN_LED, HIGH);
    delay(50);
    digitalWrite(PIN_LED, LOW);
    delay(1950);
}