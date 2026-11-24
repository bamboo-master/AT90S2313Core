/*
  wiring_shift.c - Optimized shiftIn/shiftOut for AT90S2313
  Uses direct port access and assembly for minimal size
*/

#include <avr/io.h>
#include "Arduino.h"

// ============================================================================
// Быстрые макросы для доступа к пинам (без проверок)
// ============================================================================
#define IS_PORTB_PIN(pin) ((pin) >= 7)
#define GET_BIT(pin)      ((pin) & 7)

#define SET_DATA_HIGH(pin) do { \
    if (IS_PORTB_PIN(pin)) PORTB |= (1 << GET_BIT(pin)); \
    else PORTD |= (1 << GET_BIT(pin)); \
} while(0)

#define SET_DATA_LOW(pin) do { \
    if (IS_PORTB_PIN(pin)) PORTB &= ~(1 << GET_BIT(pin)); \
    else PORTD &= ~(1 << GET_BIT(pin)); \
} while(0)

#define SET_CLOCK_HIGH(pin) do { \
    if (IS_PORTB_PIN(pin)) PORTB |= (1 << GET_BIT(pin)); \
    else PORTD |= (1 << GET_BIT(pin)); \
} while(0)

#define SET_CLOCK_LOW(pin) do { \
    if (IS_PORTB_PIN(pin)) PORTB &= ~(1 << GET_BIT(pin)); \
    else PORTD &= ~(1 << GET_BIT(pin)); \
} while(0)

#define READ_DATA(pin) (IS_PORTB_PIN(pin) ? (PINB >> GET_BIT(pin)) & 1 : (PIND >> GET_BIT(pin)) & 1)

// ============================================================================
// shiftOut - Оптимизированная версия
// ============================================================================
void shiftOut(uint8_t dataPin, uint8_t clockPin, uint8_t bitOrder, uint8_t val) {
    uint8_t i;
    uint8_t dataBit, dataPort, dataMask;
    uint8_t clockPort, clockMask;
    
    // Предвычисляем порты и маски (один раз, не в цикле!)
    if (IS_PORTB_PIN(dataPin)) {
        dataPort = 1;  // PORTB
        dataMask = 1 << GET_BIT(dataPin);
    } else {
        dataPort = 2;  // PORTD
        dataMask = 1 << GET_BIT(dataPin);
    }
    
    if (IS_PORTB_PIN(clockPin)) {
        clockPort = 1;
        clockMask = 1 << GET_BIT(clockPin);
    } else {
        clockPort = 2;
        clockMask = 1 << GET_BIT(clockPin);
    }
    
    for (i = 0; i < 8; i++) {
        // Выбираем бит для отправки
        if (bitOrder == LSBFIRST) {
            dataBit = (val >> i) & 1;
        } else {
            dataBit = (val >> (7 - i)) & 1;
        }
        
        // Устанавливаем DATA пин (прямой доступ к порту)
        if (dataPort == 1) {
            if (dataBit) PORTB |= dataMask;
            else PORTB &= ~dataMask;
        } else {
            if (dataBit) PORTD |= dataMask;
            else PORTD &= ~dataMask;
        }
        
        // Тактовый импульс
        if (clockPort == 1) {
            PORTB |= clockMask;
            PORTB &= ~clockMask;
        } else {
            PORTD |= clockMask;
            PORTD &= ~clockMask;
        }
    }
}

// ============================================================================
// shiftIn - Оптимизированная версия
// ============================================================================
uint8_t shiftIn(uint8_t dataPin, uint8_t clockPin, uint8_t bitOrder) {
    uint8_t value = 0;
    uint8_t i;
    uint8_t dataPort, dataMask;
    uint8_t clockPort, clockMask;
    
    // Предвычисляем порты и маски
    if (IS_PORTB_PIN(dataPin)) {
        dataPort = 1;
        dataMask = 1 << GET_BIT(dataPin);
    } else {
        dataPort = 2;
        dataMask = 1 << GET_BIT(dataPin);
    }
    
    if (IS_PORTB_PIN(clockPin)) {
        clockPort = 1;
        clockMask = 1 << GET_BIT(clockPin);
    } else {
        clockPort = 2;
        clockMask = 1 << GET_BIT(clockPin);
    }
    
    for (i = 0; i < 8; i++) {
        // Поднимаем CLOCK
        if (clockPort == 1) PORTB |= clockMask;
        else PORTD |= clockMask;
        
        // Читаем DATA (прямой доступ к PINx)
        uint8_t bit;
        if (dataPort == 1) {
            bit = (PINB & dataMask) ? 1 : 0;
        } else {
            bit = (PIND & dataMask) ? 1 : 0;
        }
        
        // Опускаем CLOCK
        if (clockPort == 1) PORTB &= ~clockMask;
        else PORTD &= ~clockMask;
        
        // Формируем значение
        if (bitOrder == LSBFIRST) {
            value |= (bit << i);
        } else {
            value |= (bit << (7 - i));
        }
    }
    return value;
}