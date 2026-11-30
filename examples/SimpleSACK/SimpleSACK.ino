/***********************************************************************************
*   @author Filipe Ihancis Teixeira (filipeihancist@gmail.com)
*   @brief
*   @warning
***********************************************************************************/

#include <Arduino.h>
#include "SACK.h"

// GPIO para transmissao do ACK/NACK
constexpr uint8_t PIN_SR1 = 25;

// (ja esta configurado em default os pulsos no padrao MGE)
SACK sender(PIN_SR1, LORA_ACK, LORA_NACK);


void setup()
{
    Serial.begin(115200);
    sender.begin();

    Serial.println("[SACK] Inicializado. Aguardando 4 segundos para enviar ACK...");
    delay(4000);

    sender.sendACK();
    Serial.println("[SACK] Envio concluido.");
}

void loop() {
    // sender.sendNACK();
}