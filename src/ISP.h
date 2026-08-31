template <auto& SPI>
class ISP {
    public:
    bool enter() {
        SPI.init();
        delay_ms(10);
        SPI.StartByte();
        SPI.SendByte(0xAC);
        SPI.SendByte(0x53);
        uint8_t r = SPI.SendByte(0x00); // Echo
        SPI.SendByte(0x00);
        if (r == 0x53) return true;
        return false;
    }

    uint8_t cmd(uint8_t one,uint8_t two,uint8_t three,uint8_t four = 0x00) {
        SPI.SendByte(one);
        SPI.SendByte(two);
        SPI.SendByte(three);
        return SPI.SendByte(four);
    }

    //

    void erase() {
        cmd(0xAC,0x80,0x00);
        delay_ms(100);
    }

    void commit(uint16_t word) {
        cmd(0x4C,word >> 8,word);
        delay_ms(10);
    }

    #pragma region 
    uint8_t read_lfuse() {return cmd(0x50, 0x00, 0x00);}  // Low Fuse

    uint8_t read_hfuse() {return cmd(0x58, 0x08, 0x00);}  // High Fuse

    uint8_t read_efuse() {return cmd(0x50, 0x08, 0x00);}  // Extended Fuse

    uint8_t read_lock() {return cmd(0x58, 0x00, 0x00);}  // Lock Bits

    void write_lfuse(uint8_t value) {
        cmd(0xAC, 0xA0, 0x00, value);
        delay_ms(10);
    }

    void write_hfuse(uint8_t value) {
        cmd(0xAC, 0xA8, 0x00, value);
        delay_ms(10);
    }

    void write_efuse(uint8_t value) {
        cmd(0xAC, 0xA4, 0x00, value);
        delay_ms(10);
    }

    void write_lock(uint8_t value) {
        cmd(0xAC, 0xE0, 0x00, value);
        delay_ms(10);
    }
    #pragma endregion

    // page is 128 bytes
    // avr asm is 16 bits
    // word = 2 bytes
    // lowbyte is 1 byte of two
    uint8_t read_flash(uint16_t word,bool lowbyte) 
    {
        return cmd(lowbyte ? 0x20 : 0x28,word >> 8,word & 0xFF);
    }

    // Offset is byte!!!
    void write_flash(uint8_t* data, uint16_t len,uint16_t offset) 
    {
        // For /
        for (uint8_t page = 0; page < len / 128;page++) {
            for (uint8_t i = 0; i < 64; i++) {
                uint16_t byte = i * 2 + page * 128;
                cmd(0x40,0x00,i,data[byte]);     // Low
                cmd(0x48,0x00,i,data[byte + 1]); // High
            }
            commit(page * 64 + offset);
        }

        // For %
        if (len % 128 > 0) {
            for (uint8_t i = 0; i < (len % 128) / 2; i++) {
                uint16_t byte = i * 2 + (len / 128) * 128;
                cmd(0x40,0x00,i,data[byte]);     // Low
                cmd(0x48,0x00,i,data[byte + 1]); // High
            }
            commit((len / 128) * 64 + offset);
        }
    }
    
    ///

    // Enterisp init clean write verify
    // Offset is start byte writing. ex. 0x7800 is byte, not word
    // Returns: 0 - OK , 1 - Dont enter ispmode , 2 - Dont enter ispmode after erase , 3 - Not verified
    uint8_t program(uint8_t* data, uint16_t len, uint16_t offset = 0) {
        offset /= 2; // From bytes to word

        if (!enter()) return 1;

        erase();

        if (!enter()) return 2;

        write_flash(data,len,offset);

        // Verify
        for (uint16_t word = 0;word < len / 2;word++) {
            if (data[word * 2] != read_flash(word+offset,1)) return 3;
            if (data[word * 2 + 1] != read_flash(word+offset,0)) return 3;
        }
        Spi.StopByte();
        return 0;
    }
};