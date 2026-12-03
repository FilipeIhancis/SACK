/***********************************************************************************
*   @author Filipe Ihancis Teixeira (filipeihancist@gmail.com)
*   @brief Implementação nao blqouetne  da biblioteca SACK
***********************************************************************************/

#include "SACK.h"

SACK::SACK(uint8_t txPin, uint8_t ackPulses, uint8_t nackPulses, uint16_t pulseHighMs, uint16_t pulseLowMs)
    : _txPin(txPin),
      _ackPulses(ackPulses),
      _nackPulses(nackPulses),
      _pulseHighMs(pulseHighMs),
      _pulseLowMs(pulseLowMs) {}

void SACK::begin()
{
    // Define nível LOW antes de ativar saída para evitar pulso falso no boot
    digitalWrite(_txPin, LOW);
    pinMode(_txPin, OUTPUT);
    digitalWrite(_txPin, LOW);

    _state           = State::IDLE;
    _remainingPulses = 0;
    _lastStepMs      = 0;
}

bool SACK::sendPulses(uint8_t count)
{
    // Evita sobrepor rajadas caso sendACK/sendNACK seja chamado antes do fim anterior
    if (count == 0 || _state != State::IDLE) {
        return false;
    }

    _remainingPulses = count;
    _lastStepMs      = millis();
    _state           = State::PULSE_HIGH;

    // Acende PC817 imediatamente (gera 1ª borda de descida no MGE)
    digitalWrite(_txPin, HIGH);
    return true;
}

bool SACK::sendACK()
{
    if (sendPulses(_ackPulses)) {
        Serial.printf("[SACK] Iniciando envio de ACK (%u pulsos)...\n", _ackPulses);
        return true;
    }
    return false;
}

bool SACK::sendNACK()
{
    if (sendPulses(_nackPulses)) {
        Serial.printf("[SACK] Iniciando envio de NACK (%u pulsos)...\n", _nackPulses);
        return true;
    }
    return false;
}

void SACK::update()
{
    if (_state == State::IDLE) return;

    unsigned long now = millis();

    switch (_state)
    {
        case State::PULSE_HIGH:
            if (now - _lastStepMs >= _pulseHighMs) {
                digitalWrite(_txPin, LOW); // Apaga PC817 -> retorna Bit1 para HIGH
                _lastStepMs = now;
                _state      = State::PULSE_LOW;
            }
            break;

        case State::PULSE_LOW:
            if (now - _lastStepMs >= _pulseLowMs) {
                _remainingPulses--;

                if (_remainingPulses > 0) {
                    digitalWrite(_txPin, HIGH); // Inicia próximo pulso
                    _lastStepMs = now;
                    _state      = State::PULSE_HIGH;
                } else {
                    _state = State::IDLE;
                }
            }
            break;

        case State::IDLE:
        default:
            break;
    }
}

void SACK::abort()
{
    digitalWrite(_txPin, LOW);
    _remainingPulses = 0;
    _state           = State::IDLE;
}

bool SACK::isBusy() const
{
    return _state != State::IDLE;
}

SACK::State SACK::getState() const
{
    return _state;
}

void SACK::setAckPulses(uint8_t pulses)
{
    _ackPulses = pulses;
}

void SACK::setNackPulses(uint8_t pulses)
{
    _nackPulses = pulses;
}

void SACK::setPulseTiming(uint16_t highMs, uint16_t lowMs)
{
    _pulseHighMs = highMs;
    _pulseLowMs  = lowMs;
}