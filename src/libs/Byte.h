#pragma once
#include <cstdint>
#include "c_types.h"
#include "libs/Delay.h"
#include <libs/Pin.h>

#if defined(__AVR__)
    #include <avr/io.h>
#elif defined(ESP8266)
    #include <eagle_soc.h>
    #include <gpio.h>
#endif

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

// class UART {
//     uint8_t time_us = 104; // 9600 baud = 104.17 us
//     void bitdelay(bool bit);

// public:
//     void begin(uint16_t baudrate, uint8_t RXpin = 0, uint8_t TXpin = 0);
//     void sendbyte(uint8_t byte);
// };