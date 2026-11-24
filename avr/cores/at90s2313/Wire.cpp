/*
 * Wire.cpp - I2C реализация для AT90S2313
 */

#include "Wire.h"

// ============================================
// Задержка для I2C (по умолчанию 100 кГц)
// ============================================
void TwoWire::i2c_delay(void) {
    _delay_us(5);  // для 100 кГц при 10 МГц
}

// ============================================
// Start condition
// ============================================
void TwoWire::i2c_start(void) {
    // Подтяжка высоким уровнем
    SDA_DDR &= ~(1 << SDA_BIT);
    SCL_DDR &= ~(1 << SCL_BIT);
    SDA_PORT |= (1 << SDA_BIT);
    SCL_PORT |= (1 << SCL_BIT);
    i2c_delay();
    
    // Start: SDA low при SCL high
    SDA_DDR |= (1 << SDA_BIT);
    SDA_PORT &= ~(1 << SDA_BIT);
    i2c_delay();
    
    SCL_DDR |= (1 << SCL_BIT);
    SCL_PORT &= ~(1 << SCL_BIT);
    i2c_delay();
}

// ============================================
// Stop condition
// ============================================
void TwoWire::i2c_stop(void) {
    SDA_DDR |= (1 << SDA_BIT);
    SDA_PORT &= ~(1 << SDA_BIT);
    SCL_DDR |= (1 << SCL_BIT);
    SCL_PORT &= ~(1 << SCL_BIT);
    i2c_delay();
    
    SCL_PORT |= (1 << SCL_BIT);
    i2c_delay();
    SDA_PORT |= (1 << SDA_BIT);
    i2c_delay();
    
    SDA_DDR &= ~(1 << SDA_BIT);
    SCL_DDR &= ~(1 << SCL_BIT);
}

// ============================================
// Запись байта (возвращает ACK)
// ============================================
uint8_t TwoWire::i2c_write(uint8_t data) {
    uint8_t ack;
    
    for (uint8_t i = 0; i < 8; i++) {
        if (data & 0x80) {
            SDA_DDR &= ~(1 << SDA_BIT);
            SDA_PORT |= (1 << SDA_BIT);
        } else {
            SDA_DDR |= (1 << SDA_BIT);
            SDA_PORT &= ~(1 << SDA_BIT);
        }
        i2c_delay();
        
        SCL_PORT |= (1 << SCL_BIT);
        i2c_delay();
        SCL_PORT &= ~(1 << SCL_BIT);
        i2c_delay();
        
        data <<= 1;
    }
    
    SDA_DDR &= ~(1 << SDA_BIT);
    SDA_PORT |= (1 << SDA_BIT);
    i2c_delay();
    
    SCL_PORT |= (1 << SCL_BIT);
    i2c_delay();
    ack = (SDA_PIN >> SDA_BIT) & 1;
    SCL_PORT &= ~(1 << SCL_BIT);
    i2c_delay();
    
    return ack;
}

// ============================================
// Чтение байта
// ============================================
uint8_t TwoWire::i2c_read(uint8_t last) {
    uint8_t data = 0;
    
    SDA_DDR &= ~(1 << SDA_BIT);
    SDA_PORT |= (1 << SDA_BIT);
    
    for (uint8_t i = 0; i < 8; i++) {
        SCL_PORT |= (1 << SCL_BIT);
        i2c_delay();
        data = (data << 1) | ((SDA_PIN >> SDA_BIT) & 1);
        SCL_PORT &= ~(1 << SCL_BIT);
        i2c_delay();
    }
    
    // Отправка ACK/NACK
    if (last) {
        SDA_DDR |= (1 << SDA_BIT);
        SDA_PORT &= ~(1 << SDA_BIT);  // NACK
    } else {
        SDA_DDR &= ~(1 << SDA_BIT);
        SDA_PORT |= (1 << SDA_BIT);   // ACK
    }
    i2c_delay();
    
    SCL_PORT |= (1 << SCL_BIT);
    i2c_delay();
    SCL_PORT &= ~(1 << SCL_BIT);
    i2c_delay();
    
    SDA_DDR &= ~(1 << SDA_BIT);
    SDA_PORT |= (1 << SDA_BIT);
    
    return data;
}

// ============================================
// Public методы (Arduino API)
// ============================================

void TwoWire::begin(void) {
    // Инициализация пинов
    SDA_DDR &= ~(1 << SDA_BIT);
    SCL_DDR &= ~(1 << SCL_BIT);
    SDA_PORT |= (1 << SDA_BIT);
    SCL_PORT |= (1 << SCL_BIT);
    
    _txBufferIndex = 0;
    _txBufferLength = 0;
    _rxBufferIndex = 0;
    _rxBufferLength = 0;
    _error = 0;
}

void TwoWire::begin(uint8_t address) {
    // Slave mode не поддерживается
    begin();
}

void TwoWire::end(void) {
    // Ничего не делаем
}

void TwoWire::setClock(uint32_t clock) {
    // Можно изменить задержку, но пока не трогаем
}

void TwoWire::beginTransmission(uint8_t address) {
    _address = address;
    _txBufferIndex = 0;
    _txBufferLength = 0;
    _error = 0;
}

uint8_t TwoWire::endTransmission(void) {
    return endTransmission(true);
}

uint8_t TwoWire::endTransmission(uint8_t sendStop) {
    i2c_start();
    
    // Отправка адреса (write bit)
    if (i2c_write(_address << 1) != 0) {
        _error = 2;  // адрес отклонён
        if (sendStop) i2c_stop();
        return _error;
    }
    
    // Отправка данных из буфера
    for (uint8_t i = 0; i < _txBufferLength; i++) {
        if (i2c_write(_txBuffer[i]) != 0) {
            _error = 3;  // данные отклонены
            if (sendStop) i2c_stop();
            return _error;
        }
    }
    
    if (sendStop) i2c_stop();
    return 0;  // успех
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity) {
    return requestFrom(address, quantity, true);
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop) {
    if (quantity > 32) quantity = 32;
    
    i2c_start();
    
    // Отправка адреса (read bit)
    if (i2c_write((address << 1) | 1) != 0) {
        _error = 2;
        if (sendStop) i2c_stop();
        return 0;
    }
    
    // Чтение данных
    _rxBufferLength = 0;
    for (uint8_t i = 0; i < quantity; i++) {
        _rxBuffer[i] = i2c_read(i == quantity - 1);
        _rxBufferLength++;
    }
    
    if (sendStop) i2c_stop();
    
    _rxBufferIndex = 0;
    return _rxBufferLength;
}

size_t TwoWire::write(uint8_t data) {
    if (_txBufferLength >= 32) return 0;
    _txBuffer[_txBufferLength++] = data;
    return 1;
}

size_t TwoWire::write(const uint8_t *data, size_t quantity) {
    size_t written = 0;
    while (written < quantity && _txBufferLength < 32) {
        _txBuffer[_txBufferLength++] = data[written++];
    }
    return written;
}

int TwoWire::available(void) {
    return _rxBufferLength - _rxBufferIndex;
}

int TwoWire::read(void) {
    if (_rxBufferIndex >= _rxBufferLength) return -1;
    return _rxBuffer[_rxBufferIndex++];
}

int TwoWire::peek(void) {
    if (_rxBufferIndex >= _rxBufferLength) return -1;
    return _rxBuffer[_rxBufferIndex];
}

void TwoWire::flush(void) {
    // Ничего не делаем
}

// ============================================
// Объект Wire
// ============================================
TwoWire Wire;