/***********************************************************************************
*   @author Filipe Ihancis Teixeira (filipeihancist@gmail.com)
*   @brief
*   @warning
***********************************************************************************/

#include "SACK.h"

// Obs: construtor inicia os parâmetros privados de uma vez
SACK::SACK(uint8_t txPin, uint8_t ackPulses, uint8_t nackPulses, uint16_t pulseHighMs, uint16_t pulseLowMs)
    : _txPin(txPin), _ackPulses(ackPulses), _nackPulses(nackPulses), _pulseHighMs(pulseHighMs), _pulseLowMs(pulseLowMs) {}


void SACK::begin()
{
    // Define nível LOW antes de ativar saída para evitar pulso falso no boot
    digitalWrite(_txPin, LOW);
    pinMode(_txPin, OUTPUT);
    digitalWrite(_txPin, LOW);
}

void SACK::sendPulses(uint8_t count)
{
    digitalWrite(_txPin, LOW);  // inicio em low

    for (uint8_t i = 0; i < count; ++i)
    {
        digitalWrite(_txPin, HIGH); // Acende PC817, gera borda descida p/ MGE
        delay(_pulseHighMs);
        digitalWrite(_txPin, LOW);  // Apaga PC817,  retorna Bit1 para 1
        delay(_pulseLowMs);
    }
}

void SACK::sendACK() {
    Serial.printf("[SACK] Enviando ACK (%u pulsos)...\n", _ackPulses);
    sendPulses(_ackPulses);
}

void SACK::sendNACK() {
    Serial.printf("[SACK] Enviando NACK (%u pulsos)...\n", _nackPulses);
    sendPulses(_nackPulses);
}

void SACK::setAckPulses(uint8_t pulses) {
    _ackPulses = pulses;
}

void SACK::setNackPulses(uint8_t pulses) {
    _nackPulses = pulses;
}

void SACK::setPulseTiming(uint16_t highMs, uint16_t lowMs) {
    _pulseHighMs = highMs;
    _pulseLowMs  = lowMs;
}