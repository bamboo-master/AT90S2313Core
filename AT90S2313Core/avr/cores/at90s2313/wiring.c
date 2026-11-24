/*
  wiring.c - Полная оптимизированная версия для AT90S2313
  Поддерживает все функции: delay, delayMicroseconds, millis, micros
*/

#include <avr/io.h>
#include <avr/interrupt.h>
#include "Arduino.h"

// ============================================================================
// Глобальные переменные для millis/micros
// ============================================================================
volatile unsigned long timer0_millis = 0;
volatile unsigned long timer0_overflow_count = 0;

// Timer0 overflow interrupt
ISR(TIMER0_OVF0_vect) {
    timer0_overflow_count++;
    timer0_millis++;
}

// ============================================================================
// millis()
// ============================================================================
unsigned long millis(void) {
    unsigned long m;
    uint8_t sreg = SREG;
    cli();
    m = timer0_millis;
    SREG = sreg;
    return m;
}

unsigned long micros(void) {
    unsigned long m;
    uint8_t t, sreg = SREG;
    
    cli();
    m = timer0_overflow_count;
    t = TCNT0;
    
    if ((TIFR & (1 << TOV0)) && (t < 255)) {
        m++;
    }
    SREG = sreg;
    
    #if F_CPU == 10000000UL
        return ((m << 8) + t) * 67UL / 10UL;
        
    #elif F_CPU == 8000000UL
        return ((m << 8) + t) * 8;
        
    #elif F_CPU == 7680000UL
        return ((m << 8) + t) * 64000 / 7680;
        
    #elif F_CPU == 6000000UL
        return ((m << 8) + t) * 64000 / 6000;
        
    #elif F_CPU == 4897000UL
        return ((m << 8) + t) * 64000 / 4897;
        
    #elif F_CPU == 4500000UL
        return ((m << 8) + t) * 64000 / 4500;
        
    #elif F_CPU == 4433619UL
        return ((m << 8) + t) * 64000 / 4433619;
        
    #elif F_CPU == 4000000UL
        return ((m << 8) + t) * 16;
        
    #elif F_CPU == 3579545UL
        return ((m << 8) + t) * 64000 / 3579545;
        
    #else
        return ((m << 8) + t) * (64000UL / (F_CPU / 1000000UL));
    #endif
}

// ============================================================================
// delay() - Ассемблерный для всех частот
// ============================================================================
void delay(unsigned long ms) {
    if (ms == 0) return;
    
    #if F_CPU == 10000000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 200     \n"
            "2:                     \n"
            "    ldi   r19, 10      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 8000000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 250     \n"
            "2:                     \n"
            "    ldi   r19, 32      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 7680000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 240     \n"
            "2:                     \n"
            "    ldi   r19, 32      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 6000000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 240     \n"
            "2:                     \n"
            "    ldi   r19, 25      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 4897000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 59      \n"
            "2:                     \n"
            "    ldi   r19, 83      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 4500000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 150     \n"
            "2:                     \n"
            "    ldi   r19, 30      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 4433619UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 147     \n"
            "2:                     \n"
            "    ldi   r19, 30      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 4000000UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 250     \n"
            "2:                     \n"
            "    ldi   r19, 16      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #elif F_CPU == 3579545UL
        asm volatile(
            "1:                     \n"
            "    ldi   r18, 179     \n"
            "2:                     \n"
            "    ldi   r19, 20      \n"
            "3:                     \n"
            "    dec   r19          \n"
            "    brne  3b           \n"
            "    dec   r18          \n"
            "    brne  2b           \n"
            "    subi  %A0, 1       \n"
            "    sbci  %B0, 0       \n"
            "    brne  1b           \n"
            : "+w" (ms)
            :
            : "r18", "r19"
        );
        
    #else
        #error "Unsupported F_CPU for delay()!"
    #endif
}

// ============================================================================
// delayMicroseconds()
// ============================================================================
void delayMicroseconds(unsigned int us) {
    if (us == 0) return;
    
    #if F_CPU == 10000000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 8000000UL
        asm volatile(
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 7680000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    lsr   %B0           \n"
            "    ror   %A0           \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 6000000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 4897000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 4500000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 4433619UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    lsr   %B0           \n"
            "    ror   %A0           \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 4000000UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #elif F_CPU == 3579545UL
        asm volatile(
            "    lsl   %A0           \n"
            "    rol   %B0           \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    add   %A0, %A0      \n"
            "    adc   %B0, %B0      \n"
            "    lsr   %B0           \n"
            "    ror   %A0           \n"
            "1:  sbiw  %A0, 1        \n"
            "    brne  1b            \n"
            : "+w" (us)
            :
        );
        
    #else
        #error "Unsupported F_CPU for delayMicroseconds()!"
    #endif
}

// ============================================================================
// init() - Инициализация таймеров
// ============================================================================
void init(void) {
    // Timer0 для millis/micros: prescaler = 64
    TCCR0 = (1 << CS01) | (1 << CS00);
    TCNT0 = 0;
    timer0_millis = 0;
    timer0_overflow_count = 0;
    
    // Enable Timer0 overflow interrupt
    TIMSK |= (1 << TOIE0);
    
    sei();
}