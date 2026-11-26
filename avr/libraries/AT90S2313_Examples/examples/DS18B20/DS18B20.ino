/*
  DS18B20 — чтение температуры по 1-Wire (программная реализация)
  Плата: AT90S2313
  Пин данных: PD6 (pin 6), подтяжка 4.7 кОм к +5V
  Температура выводится как псевдо-дробь: целая.сотая
*/

#define ONEWIRE_PIN 6

void ow_low() {
  pinMode(ONEWIRE_PIN, OUTPUT);
  digitalWrite(ONEWIRE_PIN, LOW);
}

void ow_release() {
  pinMode(ONEWIRE_PIN, INPUT);
}

uint8_t ow_reset() {
  ow_low();
  delayMicroseconds(480);
  ow_release();
  delayMicroseconds(70);
  uint8_t presence = digitalRead(ONEWIRE_PIN);
  delayMicroseconds(410);
  return presence;
}

void ow_write_bit(uint8_t bit) {
  ow_low();
  if (bit) {
    delayMicroseconds(6);
    ow_release();
    delayMicroseconds(64);
  } else {
    delayMicroseconds(60);
    ow_release();
    delayMicroseconds(10);
  }
}

uint8_t ow_read_bit() {
  ow_low();
  delayMicroseconds(3);
  ow_release();
  delayMicroseconds(10);
  uint8_t bit = digitalRead(ONEWIRE_PIN);
  delayMicroseconds(53);
  return bit;
}

void ow_write_byte(uint8_t data) {
  for (uint8_t i = 0; i < 8; i++) {
    ow_write_bit(data & 0x01);
    data >>= 1;
  }
}

uint8_t ow_read_byte() {
  uint8_t data = 0;
  for (uint8_t i = 0; i < 8; i++) {
    data >>= 1;
    if (ow_read_bit()) data |= 0x80;
  }
  return data;
}

void printTemp100(int16_t t100) {
  if (t100 < 0) {
    Serial.print('-');
    t100 = -t100;
  }
  Serial.print(t100 / 100);
  Serial.print('.');
  uint8_t frac = t100 % 100;
  if (frac < 10) Serial.print('0');
  Serial.print(frac);
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  ow_reset();
  ow_write_byte(0xCC);
  ow_write_byte(0x44);
  delay(750);

  ow_reset();
  ow_write_byte(0xCC);
  ow_write_byte(0xBE);

  uint8_t lsb = ow_read_byte();
  uint8_t msb = ow_read_byte();

  int16_t raw = ((int16_t)msb << 8) | lsb;
  int16_t temp100 = raw * 25 / 4;

  printTemp100(temp100);
  Serial.println();
  delay(1000);
}