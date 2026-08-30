#include "Byte.h"

#if defined(__AVR__)

    I2C::I2C() {}

    void I2C::init() {
        TWSR = 0x00;
        TWBR = 72;
    }

    void waitcmp() {
        while(!(TWCR & (1 << TWINT)));
    }

    void ByteStart() {
        TWCR = (1 << TWSTA) | (1 << TWEN) | (1 << TWINT);
        waitcmp();
    }

    void SendBuffer(uint8_t ,uint8_t len);
    void SendBytes(uint8_t byte,uint8_t len);

    void SendByte(char byte) {
        TWDR = byte;
        TWCR = (1 << TWEN) | (1 << TWINT) | (1 << TWEA);
        waitcmp();
    }

    void Stop() {
        TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
        while (TWCR & (1 << TWSTO));
    }

    I2C Wire;
#elif defined(ESP8266)

    // GPIO 4 5, D2 D1
    // NOTE Вводить пины GPIO!!
    I2C::I2C(uint8_t SDApin, uint8_t SCLpin)
    : sdapin(SDApin), sclpin(SCLpin), sda_bit(1 << SDApin), scl_bit(1 << SCLpin) {}

    void I2C::init() {
        // 1. Function select MUST be done first and NOT overwritten
        Pin::func(sdapin);
        Pin::func(sclpin);

        // 2. Set as output (enable register)
        Pin::direction(sdapin,OUTPUT);
        Pin::direction(sclpin,OUTPUT);

        // 4. Установить линии в HIGH (idle state for I2C)
        Pin::write(sdapin,1);
        Pin::write(sclpin,1);
    }

    void I2C::waitcmp() {}

    void I2C::ByteStart() {
        Pin::write(sdapin,1);
        Pin::write(sclpin,1);
        
        delay_us(5);
        
        Pin::write(sdapin,0); // SDA → LOW (START condition)
        
        delay_us(5);
        
        Pin::write(sclpin,0); // SCL → LOW (подготовка к первому биту)
    }

    void I2C::SendBit(uint8_t bit) {
        // 1. Опускаем SCL (разрешаем менять SDA)
        Pin::write(sclpin,0);

        delay_us(2); 
        
        // 2. Выставляем бит на SDA
        if (bit) {
            Pin::write(sdapin,1);
        } else {
            Pin::write(sdapin,0);
        }
        delay_us(2); // Даём линии SDA стабилизироваться
        
        // 3. Поднимаем SCL (приёмник считывает SDA)
        Pin::write(sclpin,1);
        delay_us(5); // Держим HIGH, чтобы приёмник точно успел прочитать
        
        // 4. Опускаем SCL (такт завершен)
        Pin::write(sclpin,0);
        delay_us(2);
    }

    void I2C::SendByte(uint8_t byte) {   
        for (int i = 0; i < 8; i++) {
            // Берем самый старший бит (7-й), отправляем его
            SendBit((byte >> 7) & 0x01);
            
            // Сдвигаем байт влево, чтобы следующий бит стал старшим
            byte <<= 1; 
        }
        
        // 9-й такт (ACK clock pulse)
        Pin::write(sclpin,0);
        delay_us(2);
        Pin::write(sdapin,1);
        delay_us(2);
        Pin::write(sclpin,1);
        delay_us(5);
        Pin::write(sclpin,0);
        delay_us(2);
    }

    void I2C::StopByte() {
        Pin::write(sclpin,0);
        delay_us(2);
        Pin::write(sdapin,0);
        delay_us(2);
        Pin::write(sclpin,1);
        delay_us(2);
        Pin::write(sdapin,1);
        delay_us(2);
    }

    I2C Wire(4,5);
#endif

// GPIO
SPI::SPI(uint8_t SCKpin,uint8_t MOSIpin,uint8_t MISOpin,uint8_t CSpin) :
SCK(SCKpin),MOSI(MOSIpin),MISO(MISOpin),CS(CSpin) {}

void SPI::init() {
    Pin::func(SCK);
    Pin::func(MOSI);
    Pin::func(MISO);
    Pin::func(CS);
    
    // Pin::output((1 << SCK) | (1 << MOSI) | (1 << CS));
    // Pin::input(1 << MISO);
    Pin::direction(SCK,OUTPUT);
    Pin::direction(MOSI,OUTPUT);
    Pin::direction(CS,OUTPUT);
    Pin::direction(MISO,INPUT);

    Pin::write(SCK, 0);
    Pin::write(CS, 1);
}

void SPI::StartByte() {
    // Последовательность входа в ISP (как в ArduinoISP)
    
    // 1. SCK уже в LOW (из init)
    // 2. Первый RESET LOW
    Pin::write(CS, 0);
    delay_ms(20);
    
    // 3. Короткий HIGH-импульс (сброс ISP state machine)
    Pin::write(CS, 1);
    delay_us(100);
    
    // 4. Снова RESET LOW (держим для ISP)
    Pin::write(CS, 0);
    delay_ms(50);
}

uint8_t SPI::SendByte(uint8_t byte) {
    uint8_t returnbyte = 0;

    for (uint8_t i = 0; i < 8; i++) {
        Pin::write(MOSI,(byte >> 7) & 1);
        delay_ms(100);
        byte <<= 1;

        Pin::write(SCK,1);
        delay_us(10);

        returnbyte <<= 1;
        returnbyte |= Pin::read(MISO);

        Pin::write(SCK,0);
        delay_us(10);
    }

    return returnbyte;
}

void SPI::StopByte() {
    Pin::write(CS,1);
}

SPI Spi(D5,D6,D7,D1);

// void UART::begin(uint16_t baudrate,uint8_t RXpin,uint8_t TXpin) {
//     time_us = 1000000UL / baudrate;

//     PIN_FUNC_SELECT(PERIPHS_IO_MUX_U0TXD_U,FUNC_GPIO1);

//     GPIO_REG_WRITE(GPIO_ENABLE_W1TS_ADDRESS, (1<<1));

//     gpio_write((1<<1),1);
// }

// void UART::bitdelay(bool bit) {
//     gpio_write((1<<1),bit);
//     delay_us(time_us);
// }

// void UART::sendbyte(uint8_t byte) {
//     bitdelay(0);
//     for (uint8_t i = 0; i < 8; i++) {
//         bitdelay((byte & 1));
//         byte >>= 1;
//     }
//     bitdelay(1);
// }