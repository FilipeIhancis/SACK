/***********************************************************************************
*   @author Filipe Ihancis Teixeira (filipeihancist@gmail.com)
*   @brief
*   @warning
***********************************************************************************/

#pragma once
#include <Arduino.h>

// Mesmos valores padrão configurados na biblioteca MGE (checar biblioteca)
#ifndef LORA_ACK
#define LORA_ACK  3
#endif
#ifndef LORA_NACK
#define LORA_NACK 5
#endif

// Classe Sender ACK
class SACK
{
public:

    enum class State : uint8_t {
        IDLE,
        PULSE_HIGH,
        PULSE_LOW
    };

    // Construtor da classe
    SACK(uint8_t txPin,                         //GPIO conectada ao bit de controle (SR1)
         uint8_t ackPulses   = LORA_ACK,        //num de pulsos para representar ACK (padrão: LORA_ACK)
         uint8_t nackPulses  = LORA_NACK,       //num de pulsos para representar NACK (padrão: LORA_NACK)
         uint16_t pulseHighMs = 150,             //tempo em nível HIGH por pulso em ms
         uint16_t pulseLowMs  = 150);            //tempo em nível LOW entre pulsos em ms

    // sem destrutor (sempre deve mandar nack, ack, etc em tempo de execucacao. posso criar dps)

    // configura  a GPIO em estado de repouso
    void begin();
    void update();

    // Envia a sequência de pulsos correspondente a LORA_ACK ou LORA_NACK
    void sendACK();
    void sendNACK();
    bool sendPulses(uint8_t count);
    void abort();

    bool isBusy() const;
    State getState() const;

    // Envia uma quantidade arbitrária de pulsos
    void sendPulses(uint8_t count);

    // métodos para reconfiguração em tempo de execução
    void setAckPulses(uint8_t pulses);
    void setNackPulses(uint8_t pulses);
    void setPulseTiming(uint16_t highMs, uint16_t lowMs);

private:
    uint8_t  _txPin;            // Pino de transmissao
    uint8_t  _ackPulses;        // pulsos ACK
    uint8_t  _nackPulses;       // pulsos NACK
    uint16_t _pulseHighMs;      // tempo em high (ms)
    uint16_t _pulseLowMs;       // tempo em low (ms)

    State         _state           = State::IDLE;
    uint8_t       _remainingPulses = 0;
    unsigned long _lastStepMs      = 0;
};