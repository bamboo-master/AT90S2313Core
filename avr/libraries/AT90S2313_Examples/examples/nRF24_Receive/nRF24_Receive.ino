/*
  nRF24_Receive — приём данных от nRF24L01 и вывод в UART.
  Плата: AT90S2313

  Пины:
    SPI: MISO = PB6 (13), MOSI = PB5 (12), SCK = PB7 (14)
    CE  = PB3 (10), CSN = PB4 (11)

  Формат данных (int16_t Data[8]), отправляется передатчиком:
    Data[0] = tm_sec
    Data[1] = tm_min
    Data[2] = tm_hour
    Data[3] = tm_mday
    Data[4] = tm_mon
    Data[5] = tm_wday
    Data[6] = tm_year
    Data[7] = int(outdoorTemp * 100)  // температура в сотых

  Передатчик (пример):
    if (millis() - lastNRFSend > nrfInterval) {
      lastNRFSend = millis();
      int16_t Data[8];
      Data[0] = tm.tm_sec;
      Data[1] = tm.tm_min;
      Data[2] = tm.tm_hour;
      Data[3] = tm.tm_mday;
      Data[4] = tm.tm_mon;
      Data[5] = tm.tm_wday;
      Data[6] = tm.tm_year;
      Data[7] = int(outdoorTemp * 100);
      radio.write(&Data, sizeof(Data));
    }

  Адрес приёмника и передатчика должен совпадать:
    const uint64_t pipe = 0xE8E8F0F0E2LL;
*/

#include <SPI.h>
#include <RF24.h>

#define CE_PIN  10
#define CSN_PIN 11

RF24 radio(CE_PIN, CSN_PIN);
const uint64_t pipe = 0xE8E8F0F0E2LL;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  radio.begin();
  radio.openReadingPipe(1, pipe);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    int16_t data[8];
    radio.read(&data, sizeof(data));

    // Время: часы:минуты
    Serial.print(data[2]);
    Serial.print(':');
    if (data[1] < 10) Serial.print('0');
    Serial.print(data[1]);
    Serial.print(' ');

    // Температура: целая.сотая
    int16_t rawTemp = data[7];
    int16_t absTemp = abs(rawTemp);
    int16_t tempInt = absTemp / 100;
    int16_t tempFrac = absTemp % 100;

    if (rawTemp < 0) Serial.print('-');
    Serial.print(tempInt);
    Serial.print('.');
    if (tempFrac < 10) Serial.print('0');
    Serial.println(tempFrac);
  }
}