/*
  Print.h - Base class that provides print() and println()
  Optimized for AT90S2313
*/

#ifndef Print_h
#define Print_h

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <avr/pgmspace.h>
#include "core_settings.h"

// ============================================
// PRINT_INT_TYPE определения
// ============================================
#define PRINT_INT_TYPE_LONG 1
#define PRINT_INT_TYPE_INT  2
#define PRINT_INT_TYPE_BYTE 3

#ifndef PRINT_MAX_INT_TYPE
  #define PRINT_MAX_INT_TYPE PRINT_INT_TYPE_INT
#endif

#if PRINT_MAX_INT_TYPE == PRINT_INT_TYPE_LONG
  #define PRINT_INT_TYPE            int32_t
  #define UNSIGNED_PRINT_INT_TYPE   uint32_t
#elif PRINT_MAX_INT_TYPE == PRINT_INT_TYPE_INT
  #define PRINT_INT_TYPE            int16_t
  #define UNSIGNED_PRINT_INT_TYPE   uint16_t
#else
  #define PRINT_INT_TYPE            int8_t
  #define UNSIGNED_PRINT_INT_TYPE   uint8_t
#endif

// ============================================
// Константы
// ============================================
#define DEC 10
#define HEX 16

class __FlashStringHelper;

class Print {
public:
    virtual size_t write(uint8_t c) = 0;
    virtual size_t write(const uint8_t *buffer, size_t size);
    size_t write(const char *str) {
        return write((const uint8_t*)str, strlen(str));
    }
    
    // print перегрузки
    size_t print(const char[]);
    size_t print(char);
    size_t print(int, int = DEC);
    size_t print(unsigned int, int = DEC);
    size_t print(long, int = DEC);
    size_t print(unsigned long, int = DEC);  // для uint32_t
    size_t print(float, int = 2);
    size_t print(double, int = 2);
    size_t print(const __FlashStringHelper *);
    
    // println перегрузки
    size_t println(void);
    size_t println(const char[]);
    size_t println(int, int = DEC);
    size_t println(unsigned int, int = DEC); // <-- ДОБАВЛЕНО
    size_t println(long, int = DEC);
    size_t println(unsigned long, int = DEC); // <-- ДОБАВЛЕНО для uint32_t
    size_t println(float, int = 2);
    size_t println(const __FlashStringHelper *);
    
    operator bool() { return true; }
    
private:
    void printNumber(UNSIGNED_PRINT_INT_TYPE n, uint8_t base);
    void printFloat(double number, uint8_t digits);
};

#endif // Print_h