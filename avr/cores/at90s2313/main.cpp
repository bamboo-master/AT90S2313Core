/*
 * main.cpp - Main program for AT90S2313 Core
 */

#include <Arduino.h>

// Объявления функций, которые предоставляет пользователь
extern void setup(void);
extern void loop(void);

int main(void) {
  init();
  setup();
  for (;;) {
    loop();
  }
  return 0;
}
