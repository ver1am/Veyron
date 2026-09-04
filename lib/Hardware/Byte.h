#pragma once
#include <cstdint>
#include "c_types.h"

class I2C {
    uint8_t sdapin;
    uint8_t sclpin;
    uint8_t sda_bit;
    uint8_t scl_bit;

public:
#if defined(__AVR__)
    I2C();
#elif defined(ESP8266)
    I2C(uint8_t SDApin, uint8_t SCLpin);
#endif

    void init();
    void waitcmp();
    void ByteStart();
    void SendBit(uint8_t bit);
    void SendByte(uint8_t byte);
    void StopByte();
};

extern I2C Wire;

class SPI {
    public:
    uint8_t SCK;
    uint8_t MOSI;
    uint8_t MISO;
    uint8_t CS;

    SPI(uint8_t SCKpin,uint8_t MOSIpin,
        uint8_t MISOpin,uint8_t CSpin);

    void init();

    void StartByte();

    uint8_t SendByte(uint8_t byte);

    void StopByte();
};

extern SPI Spi;

class IR {
    uint8_t IRpin;

    bool send = 0;
    uint16_t target = 0;
    uint16_t ticks = 0; 

    void blink();
    static void callback();

    static IR* instance;

    uint8_t tackt = 13;
public:
    // inits pin, you need just call NEC();
    void init();

    void NECbyte(uint8_t byte);
    void NEC(uint8_t byte0, uint8_t byte1);

    IR(uint8_t DPIN);
};

extern IR ir;

// class UART {
//     uint8_t time_us = 104; // 9600 baud = 104.17 us
//     void bitdelay(bool bit);

// public:
//     void begin(uint16_t baudrate, uint8_t RXpin = 0, uint8_t TXpin = 0);
//     void sendbyte(uint8_t byte);
// };