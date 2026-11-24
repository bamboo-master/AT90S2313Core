/*
  new.cpp - Minimal new/delete for AT90S2313
  RF24 uses new/delete for dynamic memory
*/

#include <stdlib.h>

// Эти функции нужны RF24 для динамической памяти
// На AT90S2313 с 128 байт RAM динамическая память почти не используется,
// но RF24 требует эти функции для компиляции

void* operator new(size_t size) {
    return malloc(size);
}

void* operator new[](size_t size) {
    return malloc(size);
}

void operator delete(void* ptr) {
    free(ptr);
}

void operator delete[](void* ptr) {
    free(ptr);
}