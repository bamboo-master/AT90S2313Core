/*
  Print.cpp - Minimal Print implementation for AT90S2313
*/

#include "Print.h"
#include <avr/pgmspace.h>
#include <math.h>

// ============================================
// write()
// ============================================
size_t Print::write(const uint8_t *buffer, size_t size) {
    size_t n = 0;
    while (size--) {
        n += write(*buffer++);
    }
    return n;
}

// ============================================
// printNumber()
// ============================================
void Print::printNumber(UNSIGNED_PRINT_INT_TYPE n, uint8_t base) {
    char buf[16];
    char *str = &buf[15];
    *str = '\0';
    
    if (base == HEX) {
        do {
            uint8_t digit = n & 0x0F;
            *--str = digit < 10 ? digit + '0' : digit + 'A' - 10;
            n >>= 4;
        } while (n);
    } else { // DEC
        do {
            *--str = '0' + (n % 10);
            n /= 10;
        } while (n);
    }
    
    write(str);
}

// ============================================
// printFloat()
// ============================================
void Print::printFloat(double number, uint8_t digits) {
    if (number < 0.0) {
        write('-');
        number = -number;
    }
    
    double rounding = 0.5;
    for (uint8_t i = 0; i < digits; i++) {
        rounding /= 10.0;
    }
    number += rounding;
    
    unsigned long int_part = (unsigned long)number;
    double remainder = number - (double)int_part;
    printNumber(int_part, DEC);
    
    if (digits > 0) {
        write('.');
        while (digits-- > 0) {
            remainder *= 10.0;
            int toPrint = (int)remainder;
            printNumber(toPrint, DEC);
            remainder -= toPrint;
        }
    }
}

// ============================================
// print()
// ============================================
size_t Print::print(const char s[]) {
    return write(s);
}

size_t Print::print(char c) {
    return write(c);
}

size_t Print::print(int n, int base) {
    if (base == DEC && n < 0) {
        write('-');
        printNumber((UNSIGNED_PRINT_INT_TYPE)(-n), base);
    } else {
        printNumber((UNSIGNED_PRINT_INT_TYPE)n, base);
    }
    return 0;
}

size_t Print::print(unsigned int n, int base) {
    printNumber(n, base);
    return 0;
}

size_t Print::print(long n, int base) {
    if (base == DEC && n < 0) {
        write('-');
        printNumber((UNSIGNED_PRINT_INT_TYPE)(-n), base);
    } else {
        printNumber((UNSIGNED_PRINT_INT_TYPE)n, base);
    }
    return 0;
}

size_t Print::print(unsigned long n, int base) {
    printNumber(n, base);
    return 0;
}

size_t Print::print(float n, int digits) {
    printFloat(n, digits);
    return 0;
}

size_t Print::print(double n, int digits) {
    printFloat(n, digits);
    return 0;
}

size_t Print::print(const __FlashStringHelper *ifsh) {
    PGM_P p = reinterpret_cast<PGM_P>(ifsh);
    size_t n = 0;
    while (true) {
        unsigned char c = pgm_read_byte(p++);
        if (c == 0) break;
        n += write(c);
    }
    return n;
}

// ============================================
// println()
// ============================================
size_t Print::println(void) {
    return write('\r') + write('\n');
}

size_t Print::println(const char s[]) {
    size_t n = print(s);
    n += println();
    return n;
}

size_t Print::println(int n, int base) {
    size_t r = print(n, base);
    r += println();
    return r;
}

size_t Print::println(unsigned int n, int base) {
    size_t r = print(n, base);
    r += println();
    return r;
}

size_t Print::println(long n, int base) {
    size_t r = print(n, base);
    r += println();
    return r;
}

size_t Print::println(unsigned long n, int base) {
    size_t r = print(n, base);
    r += println();
    return r;
}

size_t Print::println(float n, int digits) {
    size_t r = print(n, digits);
    r += println();
    return r;
}

size_t Print::println(const __FlashStringHelper *ifsh) {
    size_t n = print(ifsh);
    n += println();
    return n;
}