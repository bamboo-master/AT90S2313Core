/*
  wiring_digital.c - Optimized digital I/O and PWM for AT90S2313
  Исправлено: GET_BIT для PB-пинов (7-14) -> pin - 7 (а не pin & 7)
  Добавлено: attachInterrupt/detachInterrupt для INT0/INT1
*/

#include <avr/io.h>
#include <avr/interrupt.h>
#include "Arduino.h"

// ============================================================================
// Быстрые макросы
// ============================================================================
// Pin mapping: 0-6 = PD0-PD6, 7-14 = PB0-PB7
#define IS_PORTB(pin) ((pin) >= 7)
// Для PD0-PD6 (0-6): бит = pin
// Для PB0-PB7 (7-14): бит = pin - 7
#define GET_BIT(pin)  ((pin) < 7 ? (pin) : ((pin) - 7))

// ============================================================================
// pinMode()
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
// digitalWrite()
// ============================================================================
void digitalWrite(uint8_t pin, uint8_t val) {
    uint8_t bit = GET_BIT(pin);
    
    if (IS_PORTB(pin)) {
        if (val) PORTB |= (1 << bit);
        else     PORTB &= ~(1 << bit);
    } else {
        if (val) PORTD |= (1 << bit);
        else     PORTD &= ~(1 << bit);
    }
}

// ============================================================================
// digitalRead()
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
#define PWM_PIN 10

void analogWrite(uint8_t pin, uint8_t val) {
    if (pin != PWM_PIN) return;
    
    DDRB |= (1 << 3);
    TCCR1A = (1 << COM1A1) | (0 << COM1A0) | (0 << PWM11) | (1 << PWM10);
    TCCR1B = (1 << CS11) | (1 << CS10);
    OCR1A = val;
}

void initPWM(void) {
    DDRB |= (1 << 3);
    TCCR1A = (1 << COM1A1) | (0 << COM1A0) | (0 << PWM11) | (1 << PWM10);
    TCCR1B = (1 << CS11) | (1 << CS10);
    OCR1A = 0;
}

// ============================================================================
// Внешние прерывания (INT0 / INT1)
// AT90S2313: INT0 = PD2 (pin 2), INT1 = PD3 (pin 3)
// Регистры: GIMSK (маска), MCUCR (режим)
// ============================================================================
static void (*int0_func)(void) = 0;
static void (*int1_func)(void) = 0;

ISR(INT0_vect) {
    if (int0_func) int0_func();
}

ISR(INT1_vect) {
    if (int1_func) int1_func();
}

void attachInterrupt(uint8_t interruptNum, void (*userFunc)(void), int mode) {
    if (interruptNum == 0) {
        int0_func = userFunc;
        MCUCR &= ~((1 << ISC00) | (1 << ISC01));
        switch (mode) {
            case LOW:     break;
            case CHANGE:  MCUCR |= (1 << ISC00); break;
            case FALLING: MCUCR |= (1 << ISC01); break;
            case RISING:  MCUCR |= (1 << ISC00) | (1 << ISC01); break;
        }
        GIMSK |= (1 << INT0);
    } else if (interruptNum == 1) {
        int1_func = userFunc;
        MCUCR &= ~((1 << ISC10) | (1 << ISC11));
        switch (mode) {
            case LOW:     break;
            case CHANGE:  MCUCR |= (1 << ISC10); break;
            case FALLING: MCUCR |= (1 << ISC11); break;
            case RISING:  MCUCR |= (1 << ISC10) | (1 << ISC11); break;
        }
        GIMSK |= (1 << INT1);
    }
}

void detachInterrupt(uint8_t interruptNum) {
    if (interruptNum == 0) {
        GIMSK &= ~(1 << INT0);
        int0_func = 0;
    } else if (interruptNum == 1) {
        GIMSK &= ~(1 << INT1);
        int1_func = 0;
    }
}