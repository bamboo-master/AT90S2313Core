/*
  SPI.h - Программный SPI (bit-bang) для AT90S2313
  Пины (фиксированы):
    MISO = PB6 (Arduino pin 13, вывод 18)
    MOSI = PB5 (Arduino pin 12, вывод 17)
    SCK  = PB7 (Arduino pin 14, вывод 19)
  CSN и CE — пользовательские (не входят в SPI):
    CSN  = PB4 (Arduino pin 11, вывод 16)
    CE   = PB3 (Arduino pin 10, вывод 15)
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
// Пины SPI на AT90S2313 (номера битов PORTB)
// ============================================
#define SPI_MISO_BIT  6   // PB6
#define SPI_MOSI_BIT  5   // PB5
#define SPI_SCK_BIT   7   // PB7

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