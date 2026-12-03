#include <Arduino.h>
#include "SACK.h"

constexpr uint8_t PIN_SR1 = 25;
SACK sender(PIN_SR1, LORA_ACK, LORA_NACK, 150, 150);

unsigned long bootMs = 0;
bool sent = false;

void setup()
{
    Serial.begin(115200);
    sender.begin();
    bootMs = millis();
}

void loop()
{
    // Mantém a máquina de estados rodando em paralelo
    sender.update();

    // Dispara ACK após 4 segundos sem bloquear o setup()
    if (!sent && (millis() - bootMs >= 4000)) {
        sent = true;
        sender.sendACK();
    }

    // só permite entrar em sleep ou seguir fluxo após concluir os pulsos
    if (sent && !sender.isBusy()) {
        // Rajada finalizada com segurança
    }
}