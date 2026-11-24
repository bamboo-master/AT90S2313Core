/*
  wiring_digital.c - Optimized digital I/O and PWM for AT90S2313
*/

#include <avr/io.h>
#include "Arduino.h"

// ============================================================================
// Быстрые макросы вместо таблиц и проверок (0 байт overhead)
// ============================================================================
// Pin mapping: 0-6=PD0-PD6, 7-14=PB0-PB7
#define IS_PORTB(pin) ((pin) >= 7)
#define GET_BIT(pin)  ((pin) & 7)

// ============================================================================
// pinMode() - Без таблиц, без проверок (10-15 байт)
// ============================================================================
void pinMode(uint8_t pin, uint8_t mode) {
    uint8_t bit = GET_BIT(pin);
    
    if (IS_PORTB(pin)) {
        if (mode == OUTPUT) {
            DDRB |= (1 << bit);
        } else {
            DDRB &= ~(1 << bit);
            if (mode == INPUT_PULLUP) {
                PORTB |= (1 << bit);
            }
        }
    } else {
        if (mode == OUTPUT) {
            DDRD |= (1 << bit);
        } else {
            DDRD &= ~(1 << bit);
            if (mode == INPUT_PULLUP) {
                PORTD |= (1 << bit);
            }
        }
    }
}

// ============================================================================
// digitalWrite() - Максимально быстро (6-8 байт)
// ============================================================================
void digitalWrite(uint8_t pin, uint8_t val) {
    uint8_t bit = GET_BIT(pin);
    
    if (IS_PORTB(pin)) {
        if (val) {
            PORTB |= (1 << bit);
        } else {
            PORTB &= ~(1 << bit);
        }
    } else {
        if (val) {
            PORTD |= (1 << bit);
        } else {
            PORTD &= ~(1 << bit);
        }
    }
}

// ============================================================================
// digitalRead() - Минимальный код (5-7 байт)
// ============================================================================
int digitalRead(uint8_t pin) {
    uint8_t bit = GET_BIT(pin);
    
    if (IS_PORTB(pin)) {
        return (PINB >> bit) & 1;
    } else {
        return (PIND >> bit) & 1;
    }
}

// ============================================================================
// ШИМ (PWM) на PB3/OC1
// ============================================================================
// PB3 имеет номер 10 в вашей нумерации (PIN_PB3 = 10)
#define PWM_PIN 10

void analogWrite(uint8_t pin, uint8_t val) {
    if (pin != PWM_PIN) return;
    
    // Настраиваем PB3 как выход для ШИМ
    DDRB |= (1 << 3);
    
    // 8-bit PWM, non-inverted
    TCCR1A = (1 << COM1A1) | (0 << COM1A0) | (0 << PWM11) | (1 << PWM10);
    TCCR1B = (1 << CS11) | (1 << CS10);  // prescaler 64
    
    OCR1A = val;
}

// ============================================================================
// Инициализация ШИМ (вызывать из setup() если нужно)
// ============================================================================
void initPWM(void) {
    // Предустановка для ШИМ на PB3
    DDRB |= (1 << 3);
    TCCR1A = (1 << COM1A1) | (0 << COM1A0) | (0 << PWM11) | (1 << PWM10);
    TCCR1B = (1 << CS11) | (1 << CS10);
    OCR1A = 0;
}