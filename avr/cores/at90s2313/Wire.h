/*
 * Wire.h - I2C library для AT90S2313
 * На основе SoftI2CMaster, совместим с Arduino API
 * Пины: PB0 (SDA), PB1 (SCL)
 */

#ifndef Wire_h
#define Wire_h

#include <inttypes.h>
#include <stddef.h>
#include <avr/io.h>
#include <util/delay.h>

// ============================================
// Настройка пинов I2C
// ============================================
#define SDA_DDR     DDRB
#define SDA_PORT    PORTB
#define SDA_PIN     PINB
#define SDA_BIT     0

#define SCL_DDR     DDRB
#define SCL_PORT    PORTB
#define SCL_PIN     PINB
#define SCL_BIT     1

// ============================================
// Класс TwoWire (Arduino совместимый)
// ============================================
class TwoWire {
public:
    // Инициализация I2C
    void begin(void);
    void begin(uint8_t address);  // Slave mode (не реализован)
    void end(void);
    
    // Настройка скорости
    void setClock(uint32_t clock);
    
    // Master операции
    void beginTransmission(uint8_t address);
    uint8_t endTransmission(void);
    uint8_t endTransmission(uint8_t sendStop);
    uint8_t requestFrom(uint8_t address, uint8_t quantity);
    uint8_t requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop);
    
    // Запись данных
    size_t write(uint8_t data);
    size_t write(const uint8_t *data, size_t quantity);
    
    // Чтение данных
    int available(void);
    int read(void);
    int peek(void);
    void flush(void);
    
    // Проверка на наличие
    operator bool(void) { return true; }
    
private:
    uint8_t _address;           // текущий адрес
    uint8_t _txBuffer[32];      // буфер отправки
    uint8_t _txBufferIndex;     // текущая позиция в буфере
    uint8_t _txBufferLength;    // длина данных в буфере
    uint8_t _rxBuffer[32];      // буфер приёма
    uint8_t _rxBufferIndex;     // текущая позиция чтения
    uint8_t _rxBufferLength;    // длина данных в буфере
    uint8_t _error;             // последняя ошибка
    
    // Внутренние функции
    void i2c_start(void);
    void i2c_stop(void);
    uint8_t i2c_write(uint8_t data);
    uint8_t i2c_read(uint8_t last);
    void i2c_delay(void);
};

extern TwoWire Wire;

#endif