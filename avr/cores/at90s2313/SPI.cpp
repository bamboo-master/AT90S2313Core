/*
  SPI.cpp - Программный SPI (bit-bang) для AT90S2313
  Прямое управление регистрами DDRB/PORTB/PINB.
  Пины: MISO=PB6, MOSI=PB5, SCK=PB7.
*/

#include "SPI.h"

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
    // MOSI и SCK — выходы, MISO — вход
    DDRB |=  (1 << SPI_MOSI_BIT);
    DDRB |=  (1 << SPI_SCK_BIT);
    DDRB &= ~(1 << SPI_MISO_BIT);

    // SCK и MOSI в LOW, MISO без подтяжки
    PORTB &= ~(1 << SPI_MOSI_BIT);
    PORTB &= ~(1 << SPI_SCK_BIT);
    PORTB &= ~(1 << SPI_MISO_BIT);
}

void SPIClass::begin(SPISettings settings) {
    begin();
}

void SPIClass::end() {}

// ============================================
// transfer() - Mode 0, MSB-first
// ============================================
uint8_t SPIClass::transfer(uint8_t data) {
    uint8_t received = 0;
    uint8_t oldSREG = SREG;
    cli();

    for (uint8_t i = 0; i < 8; i++) {
        // Выставляем MOSI (старший бит первым)
        if (data & 0x80) PORTB |=  (1 << SPI_MOSI_BIT);
        else             PORTB &= ~(1 << SPI_MOSI_BIT);
        data <<= 1;

        // SCK HIGH — слейв читает MOSI
        PORTB |= (1 << SPI_SCK_BIT);

        // Читаем MISO
        received <<= 1;
        if (PINB & (1 << SPI_MISO_BIT)) received |= 1;

        // SCK LOW
        PORTB &= ~(1 << SPI_SCK_BIT);
    }

    SREG = oldSREG;
    return received;
}

// ============================================
// transfer16()
// ============================================
uint16_t SPIClass::transfer16(uint16_t data) {
    uint16_t received = 0;
    received  = (uint16_t)transfer((uint8_t)(data >> 8)) << 8;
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
// Управление SPI (заглушки, как в TinySPI)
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