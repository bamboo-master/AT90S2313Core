/*
  core_settings.h - Disable features to save flash/RAM
  For AT90S2313 with 2KB flash, 128B RAM
*/

#ifndef core_settings_h
#define core_settings_h

// ============================================
// Print settings
// ============================================
#ifndef PRINT_MAX_INT_TYPE
  #define PRINT_MAX_INT_TYPE PRINT_INT_TYPE_INT   // 16-bit экономит ~100 байт
#endif

// Какие системы счисления нужны
#define PRINT_USE_BASE_DEC
#define PRINT_USE_BASE_HEX
//#define PRINT_USE_BASE_BIN
//#define PRINT_USE_BASE_OCT

// ============================================
// Отключить проверки (экономит ~50 байт)
// ============================================
// #define DISABLE_SAFEMODE

// ============================================
// Отключить ненужные функции
// ============================================
// #define DISABLEMILLIS
// #define DISABLEMICROS

#endif