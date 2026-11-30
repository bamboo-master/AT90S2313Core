/*
  HardwareSerial.h - Optimized UART for AT90S2313
  Combines assembly macros with minimal footprint
*/

#ifndef HardwareSerial_h
#define HardwareSerial_h

#include "Print.h"

class HardwareSerial : public Print {
public:
    HardwareSerial();
    
    void begin(unsigned long baud);
    void end();
    
    int available();
    int read();
    int peek();
    void flush();
    
    virtual size_t write(uint8_t c) override;
    using Print::write;
    
    operator bool() { return true; }

long parseInt() {
    long value = 0;
    bool negative = false;
    bool started = false;
    while (available() || started) {
        if (!available()) continue;
        char c = read();
        if (c == '-') { negative = true; started = true; }
        else if (c >= '0' && c <= '9') { value = value * 10 + (c - '0'); started = true; }
        else break;
    }
    return negative ? -value : value;
}
};

extern HardwareSerial Serial;

#endif // HardwareSerial_h
