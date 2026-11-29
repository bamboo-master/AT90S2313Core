/*
  LM75A — чтение температуры по I2C 
  Плата: AT90S2313
  Пины: SDA = PB0 (pin 7), SCL = PB1 (pin 8)
  Адрес LM75A по умолчанию: 0x48
  Разрешение: 11 бит (0.125 °C)
  Вывод: целая.сотая (например, 25.25)
*/

#include <Wire.h>

//#define LM75A_ADDR 0x48 /* A0 - 0; A1 - 0; A2 - 0; */
//#define LM75A_ADDR 0x49 /* A0 - 1; A1 - 0; A2 - 0; */
//#define LM75A_ADDR 0x4A /* A0 - 0; A1 - 1; A2 - 0; */
//#define LM75A_ADDR 0x4B /* A0 - 1; A1 - 1; A2 - 0; */
//#define LM75A_ADDR 0x4C /* A0 - 0; A1 - 0; A2 - 1; */
//#define LM75A_ADDR 0x4D /* A0 - 1; A1 - 0; A2 - 1; */
//#define LM75A_ADDR 0x4E /* A0 - 0; A1 - 1; A2 - 1; */
#define LM75A_ADDR 0x4F /* A0 - 1; A1 - 1; A2 - 1; */

void printTemp100(int32_t t100) {
  if (t100 < 0) {
    Serial.print('-');
    t100 = -t100;
  }
  Serial.print(t100 / 100);
  Serial.print('.');
  int32_t frac = t100 % 100;
  if (frac < 10) Serial.print('0');
  Serial.print(frac);
}

void setup() {
  Wire.begin();
  Serial.begin(9600);
}

void loop() {
  Wire.beginTransmission(LM75A_ADDR);
  Wire.write(0x00);
  Wire.endTransmission();

  Wire.requestFrom(LM75A_ADDR, (uint8_t)2);
  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();

  int16_t raw = ((int16_t)msb << 8) | lsb;
  raw >>= 5;  // 11 бит, единицы 0.125 °C

  // 0.125 °C = 1/8. Переводим в сотые: raw * 100 / 8 = raw * 25 / 2
  int32_t temp100 = (int32_t)raw * 25 / 2;

  printTemp100(temp100);
  Serial.println();
  delay(1000);
}