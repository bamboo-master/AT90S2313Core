// WMath.cpp - уменьшенная версия для AT90S2313
#include <stdlib.h>
#include <stdint.h>

static uint16_t _seed = 1;

void randomSeed(uint16_t seed) {
    if (seed != 0) _seed = seed;
}

// Простой LCG генератор
int32_t random(int32_t howbig) {
    if (howbig == 0) return 0;
    _seed = _seed * 1103515245 + 12345;
    return (_seed >> 8) % howbig;
}

int32_t random(int32_t howsmall, int32_t howbig) {
    if (howsmall >= howbig) return howsmall;
    return random(howbig - howsmall) + howsmall;
}

uint16_t makeWord(uint16_t w) { return w; }
uint16_t makeWord(uint8_t h, uint8_t l) { return (h << 8) | l; }
