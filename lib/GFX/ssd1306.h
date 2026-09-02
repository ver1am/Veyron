// I2C

#include <cstdint>
#include "Byte.h"

#define DEVICE_X 128
#define DEVICE_Y 32

#define DEVICE_WRITE ((0x3C << 1) | 0)
#define SETTINGS 0x00
#define PIXELS 0x40
#define PAGES 0x20
#define SETCOLUMN 0x21
#define SETPAGE 0x22 // ex. 0x22, 0x00, 0x07
#define MUX 0xA8 // ex. 0xA8 0x1F
#define COMPINS 0xDA

#define CONTRAST 0x81 // ex. 0x81, 0x7F // 0x81, 0xFF
#define HRZ 0x00
#define VRL 0x01
#define TURN_OFF 0xAE
#define TURN_ON 0xAF
#define POMP 0x8D
#define POMP_ON 0x14
#define POMP_OFF 0x10
#define ROTATE_I 0xC8
#define ROTATE__ 0xA1
#define ROTATE_IX 0xC0
#define ROTATE__X 0xA0

#define PAGE_MODE 0x02

struct ssd1306driver {
    using cmd = uint8_t;
    using frame = uint8_t;
    static constexpr inline cmd init[] = {
        TURN_OFF,
        PAGES,
        HRZ,
        
        MUX,
        DEVICE_Y-1,

        COMPINS,
        0x02, // NOTE Если не работает причина может в этом. Разница в экранах

        SETPAGE,
        0x00, 
        (DEVICE_Y-1)/8,
        SETCOLUMN,
        0,
        DEVICE_X-1,

        POMP,
        POMP_ON,
        TURN_ON,
    };
    static constexpr cmd initlen = sizeof(init) / sizeof(init[0]);
    static constexpr cmd width = DEVICE_X;
    static constexpr cmd height = DEVICE_Y;
    static constexpr cmd write = DEVICE_WRITE;
    static constexpr cmd settings = SETTINGS;
    static constexpr cmd draw = PIXELS;

    static void initf() {
        Wire.init();
        
        // Интересный факт: Команды какого то хуя нужно отдельно отправлять
        for (uint8_t i = 0; i < initlen; i++) {
            Wire.ByteStart();
            Wire.SendByte(write);
            Wire.SendByte(settings);
            Wire.SendByte(init[i]);
            Wire.StopByte();
        }
    }

    static void sendcmd(uint8_t cmd) {
        Wire.ByteStart();
        Wire.SendByte(write);
        Wire.SendByte(settings);
        Wire.SendByte(cmd);
        Wire.StopByte();
    }

    static void ToVRAM(frame* framebuffer, uint16_t len) {
        Wire.ByteStart();
        Wire.SendByte(write);
        Wire.SendByte(draw);
        for (uint16_t i = 0; i < len; i++) {
            Wire.SendByte(framebuffer[i]);
        }
        Wire.StopByte();
    }

    // 0-3
    static inline void rotate(uint8_t rot) {
        sendcmd(rot % 2 == 0 ? ROTATE__X : ROTATE__);
        sendcmd(rot >= 2 ? ROTATE_I : ROTATE_IX);
    }
};
