/*
  LM75A — чтение температуры по I2C (Wire, bit-bang)
  Плата: AT90S2313
  Пины: SDA = PB0 (pin 7), SCL = PB1 (pin 8)
  Адрес LM75A по умолчанию: 0x48
  Температура выводится как псевдо-дробь: целая.десятая
*/

#include <Wire.h>

#define LM75A_ADDR 0x48

void printTemp10(int16_t t10) {
  if (t10 < 0) {
    Serial.print('-');
    t10 = -t10;
  }
  Serial.print(t10 / 10);
  Serial.print('.');
  uint8_t frac = t10 % 10;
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
  raw >>= 7;

  int16_t temp10 = raw * 5;  // десятые градуса

  printTemp10(temp10);
  Serial.println();
  delay(1000);
}