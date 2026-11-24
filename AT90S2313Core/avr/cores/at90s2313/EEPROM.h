/*
  EEPROM.h - Minimal EEPROM library for AT90S2313
  Uses existing definitions from io2313.h
*/

#ifndef EEPROM_h
#define EEPROM_h

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>

// ============================================
// Биты EEPROM (из даташита)
// ============================================
#define EERE    0  // Бит чтения
#define EEWE    1  // Бит записи
#define EEMWE   2  // Бит разрешения записи

// ============================================
// Класс EEPROM
// ============================================
class EEPROMClass {
public:
    // Чтение байта
    inline uint8_t read(uint8_t addr) {
        // Ждем окончания предыдущей записи
        while (EECR & (1 << EEWE));
        
        // Устанавливаем адрес
        EEAR = addr;
        
        // Запускаем чтение
        EECR |= (1 << EERE);
        
        // Возвращаем данные
        return EEDR;
    }
    
    // Запись байта
    inline void write(uint8_t addr, uint8_t data) {
        // Ждем окончания предыдущей записи
        while (EECR & (1 << EEWE));
        
        // Отключаем прерывания
        uint8_t sreg = SREG;
        cli();
        
        // Устанавливаем адрес и данные
        EEAR = addr;
        EEDR = data;
        
        // Разрешаем запись
        EECR |= (1 << EEMWE);
        
        // Запускаем запись (должно быть в течение 4 тактов после EEMWE)
        EECR |= (1 << EEWE);
        
        // Восстанавливаем прерывания
        SREG = sreg;
    }
    
    // Обновление (запись только если изменилось)
    inline void update(uint8_t addr, uint8_t data) {
        if (read(addr) != data) {
            write(addr, data);
        }
    }
    
    // Запись массива
    inline void writeBlock(uint8_t startAddr, const uint8_t* data, uint8_t len) {
        for (uint8_t i = 0; i < len; i++) {
            write(startAddr + i, data[i]);
        }
    }
    
    // Чтение массива
    inline void readBlock(uint8_t startAddr, uint8_t* data, uint8_t len) {
        for (uint8_t i = 0; i < len; i++) {
            data[i] = read(startAddr + i);
        }
    }
};

// ============================================
// Глобальный объект
// ============================================
extern EEPROMClass EEPROM;

#endif // EEPROM_h