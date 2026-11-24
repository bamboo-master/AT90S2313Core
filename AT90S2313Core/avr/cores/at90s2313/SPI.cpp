/*
  SPI.cpp - SPI implementation for AT90S2313
*/

#include "SPI.h"

// ============================================
// Регистры порта B
// ============================================
#define PORTB_ADDR  0x18
#define DDRB_ADDR   0x17
#define PINB_ADDR   0x16

// ============================================
// Глобальный объект
// ============================================
SPIClass SPI;

// ============================================
// Конструктор
// ============================================
SPIClass::SPIClass() {
    _bitOrder = MSBFIRST;
    _dataMode = SPI_MODE0;
    _clockDivider = SPI_CLOCK_DIV4;
}

// ============================================
// begin()
// ============================================
void SPIClass::begin() {
    // Настройка пинов
    asm volatile(
        // MOSI и SCK как выходы
        "sbi   %0, %1      \n\t"  // DDRB, MOSI_BIT
        "sbi   %0, %2      \n\t"  // DDRB, SCK_BIT
        // MISO как вход
        "cbi   %0, %3      \n\t"  // DDRB, MISO_BIT
        // Отключаем подтяжку на MISO
        "cbi   %4, %3      \n\t"  // PORTB, MISO_BIT
        // SCK и MOSI в LOW
        "cbi   %4, %1      \n\t"  // PORTB, MOSI_BIT
        "cbi   %4, %2      \n\t"  // PORTB, SCK_BIT
        :
        : "I" (_SFR_IO_ADDR(DDRB)),
          "M" (RF24_MOSI_PIN & 7),
          "M" (RF24_SCK_PIN & 7),
          "M" (RF24_MISO_PIN & 7),
          "I" (_SFR_IO_ADDR(PORTB))
        :
    );
}

void SPIClass::begin(SPISettings settings) {
    begin();
}

void SPIClass::end() {}

// ============================================
// transfer() - Ассемблерная версия
// ============================================
uint8_t SPIClass::transfer(uint8_t data) {
    uint8_t received;
    
    asm volatile(
        "ldi   r19, 0      \n\t"  // received = 0
        "ldi   r20, 8      \n\t"  // счетчик = 8
        
        "1:                 \n\t"
        // Устанавливаем MOSI
        "lsl   %0          \n\t"  // data <<= 1
        "brcc  2f          \n\t"
        "sbi   %1, %2      \n\t"  // PORTB, MOSI_BIT = HIGH
        "rjmp  3f          \n\t"
        "2:                 \n\t"
        "cbi   %1, %2      \n\t"  // PORTB, MOSI_BIT = LOW
        "3:                 \n\t"
        
        // SCK HIGH
        "sbi   %1, %3      \n\t"  // PORTB, SCK_BIT = HIGH
        
        // Читаем MISO
        "lsl   r19         \n\t"  // received <<= 1
        "sbic  %4, %5      \n\t"  // if (PINB & MISO_BIT)
        "ori   r19, 1      \n\t"  // received |= 1
        
        // SCK LOW
        "cbi   %1, %3      \n\t"  // PORTB, SCK_BIT = LOW
        
        "dec   r20         \n\t"
        "brne  1b          \n\t"
        
        "mov   %0, r19     \n\t"  // return received
        : "+r" (data)
        : "I" (_SFR_IO_ADDR(PORTB)),
          "M" (RF24_MOSI_PIN & 7),
          "M" (RF24_SCK_PIN & 7),
          "I" (_SFR_IO_ADDR(PINB)),
          "M" (RF24_MISO_PIN & 7)
        : "r19", "r20"
    );
    
    return data;
}

// ============================================
// transfer16()
// ============================================
uint16_t SPIClass::transfer16(uint16_t data) {
    uint16_t received = 0;
    received = (uint16_t)transfer((uint8_t)(data >> 8)) << 8;
    received |= transfer((uint8_t)data);
    return received;
}

// ============================================
// transfer() - Массовая передача
// ============================================
void SPIClass::transfer(void *buf, size_t count) {
    uint8_t *buffer = (uint8_t*)buf;
    for (size_t i = 0; i < count; i++) {
        buffer[i] = transfer(buffer[i]);
    }
}

// ============================================
// Управление SPI
// ============================================
void SPIClass::beginTransaction(SPISettings settings) {}
void SPIClass::endTransaction(void) {}

void SPIClass::setBitOrder(uint8_t bitOrder) {
    _bitOrder = bitOrder;
}

void SPIClass::setDataMode(uint8_t dataMode) {
    _dataMode = dataMode;
}

void SPIClass::setClockDivider(uint8_t divider) {
    _clockDivider = divider;
}