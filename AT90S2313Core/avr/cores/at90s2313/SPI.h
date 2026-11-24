/*
  SPI.h - Minimal SPI for RF24 compatibility
  Pins match AT90S2313 programming pins
*/

#ifndef SPI_h
#define SPI_h

#include <Arduino.h>

// ============================================
// Константы SPI
// ============================================
#define SPI_MODE0 0x00
#define SPI_MODE1 0x01
#define SPI_MODE2 0x02
#define SPI_MODE3 0x03

// Константы для делителя частоты (RF24 использует их)
#define SPI_CLOCK_DIV2   0x00
#define SPI_CLOCK_DIV4   0x01
#define SPI_CLOCK_DIV8   0x02
#define SPI_CLOCK_DIV16  0x03
#define SPI_CLOCK_DIV32  0x04
#define SPI_CLOCK_DIV64  0x05
#define SPI_CLOCK_DIV128 0x06

#define LSBFIRST 0
#define MSBFIRST 1

// ============================================
// Пины SPI на AT90S2313
// ============================================
#define RF24_MISO_PIN 13   // PB6 - вывод 18
#define RF24_MOSI_PIN 12   // PB5 - вывод 17
#define RF24_SCK_PIN  14   // PB7 - вывод 19
#define RF24_CSN_PIN  11   // PB4 - вывод 16
#define RF24_CE_PIN   10   // PB3 - вывод 15

// ============================================
// SPISettings - заглушка для RF24
// ============================================
class SPISettings {
public:
    SPISettings() {}
    SPISettings(uint32_t clock, uint8_t bitOrder, uint8_t dataMode) {}
};

// ============================================
// SPIClass - основной класс
// ============================================
class SPIClass {
public:
    SPIClass();
    
    void begin();
    void begin(SPISettings settings);
    void end();
    
    uint8_t transfer(uint8_t data);
    uint16_t transfer16(uint16_t data);
    void transfer(void *buf, size_t count);
    
    void beginTransaction(SPISettings settings);
    void endTransaction(void);
    
    void setBitOrder(uint8_t bitOrder);
    void setDataMode(uint8_t dataMode);
    void setClockDivider(uint8_t divider);
    
    operator bool() { return true; }
    
private:
    uint8_t _bitOrder;
    uint8_t _dataMode;
    uint8_t _clockDivider;
};

// ============================================
// Глобальный объект SPI
// ============================================
extern SPIClass SPI;

#endif // SPI_h