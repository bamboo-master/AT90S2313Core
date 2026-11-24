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
};

extern HardwareSerial Serial;

#endif // HardwareSerial_h
