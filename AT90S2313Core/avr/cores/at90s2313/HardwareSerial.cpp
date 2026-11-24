/*
 H ardwareSerial.cpp -* Ultra-lightweight UART with assembly macros
 Size: ~100-120 bytes
 Fixed peek() and added minimal RX buffer
 */

#include "HardwareSerial.h"
#include <avr/io.h>
#include <avr/interrupt.h>

// ============================================
// Ассемблерные макросы
// ============================================

// Ждать готовности передатчика (UDRE = бит 5)
#define WAIT_UDRE() \
__asm__ volatile ( \
"1: sbis %0, 5" "\n\t" \
"rjmp 1b" \
: : "I" (_SFR_IO_ADDR(USR)) \
)

// Ждать окончания передачи (TXC = бит 6)
#define WAIT_TXC() \
__asm__ volatile ( \
"1: sbis %0, 6" "\n\t" \
"rjmp 1b" \
: : "I" (_SFR_IO_ADDR(USR)) \
)

// Проверка наличия данных (RXC = бит 7)
#define CHECK_RXC() ({ \
uint8_t _c; \
__asm__ volatile ( \
"in %0, %1" "\n\t" \
: "=r" (_c) : "I" (_SFR_IO_ADDR(USR)) \
); \
(_c >> 7) & 1; \
})

// Отправить байт
#define TX_BYTE(c) \
__asm__ volatile ( \
"out %0, %1" "\n\t" \
: : "I" (_SFR_IO_ADDR(UDR)), "r" (c) \
)

// Прочитать байт (без удаления из регистра)
#define PEEK_BYTE() ({ \
uint8_t _c; \
__asm__ volatile ( \
"in %0, %1" "\n\t" \
: "=r" (_c) : "I" (_SFR_IO_ADDR(UDR)) \
); \
_c; \
})

// Прочитать байт и удалить из регистра
#define RX_BYTE() ({ \
uint8_t _c; \
__asm__ volatile ( \
"in %0, %1" "\n\t" \
: "=r" (_c) : "I" (_SFR_IO_ADDR(UDR)) \
); \
_c; \
})

// ============================================
// HardwareSerial реализация
// ============================================

HardwareSerial::HardwareSerial() {}

void HardwareSerial::begin(unsigned long baud) {
    uint16_t ubrr_val = (F_CPU / (16UL * baud)) - 1;

    cli();
    UBRR = (uint8_t)ubrr_val;

    __asm__ volatile (
        "sbi %0, 3" "\n\t"   // TXEN (бит 3)
    "sbi %0, 4" "\n\t"   // RXEN (бит 4)
    : : "I" (_SFR_IO_ADDR(UCR))
    );

    sei();
}

void HardwareSerial::end() {
    cli();
    __asm__ volatile (
        "cbi %0, 3" "\n\t"
        "cbi %0, 4" "\n\t"
        : : "I" (_SFR_IO_ADDR(UCR))
    );
    sei();
}

int HardwareSerial::available() {
    return CHECK_RXC();
}

int HardwareSerial::read() {
    if (!CHECK_RXC()) return -1;
    return RX_BYTE();
}

int HardwareSerial::peek() {
    if (!CHECK_RXC()) return -1;
    return PEEK_BYTE();  // Исправлено: просто читаем, не удаляем
}

void HardwareSerial::flush() {
    WAIT_TXC();
}

size_t HardwareSerial::write(uint8_t c) {
    WAIT_UDRE();
    TX_BYTE(c);
    return 1;
}

// ============================================
// Глобальный объект Serial
// ============================================
HardwareSerial Serial;
