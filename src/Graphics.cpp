


// namespace UI {
    
    // * VERTICAL
    // void Text(const char text[], uint8_t* x, uint8_t* y, char bits) {
    //     for (uint8_t i = 0; text[i] != 0; i++, *y += SIZESYM+1) {
    
    //         if (DEVICE_Y-*y <= SIZESYM+1) {
    //             *x += bits; // 8 bits + 1 zazor
    //             *y = 0;
    //         }

    //         const uint8_t* data = nullptr;

    //         for (uint8_t j = 0; i < NUMSYMBOLS; j++) {
    //             char curent_ch = pgm_read_byte(&symbols[j].ch);
    //             if (curent_ch == text[i]) {
    //                 data = symbols[j].data;
    //                 break;
    //             }
    //         }

    //         gfx::Setpxs(*x,*y,data,1);
    //     }
    // }

    // HORIZONTAL
//     void Text(const char text[], uint8_t* x, uint8_t* y, char bits) {
//         for (uint8_t i = 0; text[i] != 0; i++, *x += SIZESYM+1) {
    
//             if (DEVICE_X-*x <= SIZESYM+1) {
//                 *y += bits; // 8 bits + 1 zazor
//                 *x = 0;
//             }

//             const uint8_t* data = nullptr;

//             for (uint8_t j = 0; i < NUMSYMBOLS; j++) {
//                 char curent_ch = pgm_read_byte(&symbols[j].ch);
//                 if (curent_ch == text[i]) {
//                     data = symbols[j].data;
//                     break;
//                 }
//             }

//             gfx::Setpxs(*x,*y,data,1);
//         }
//     }

// }

// namespace gfx {
//     void Getpxs(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t* buffpxs) {
//         const uint8_t height = x2 - y1;
//         const uint8_t page = y1 / 8;
//         const uint8_t bit_offset = y1 % 8;
//         for (uint8_t i = 0; i < height; i++) {
//             buffpxs[i] = 0;
//             for (uint8_t j = 0; j < 8; j++) {
//                 uint16_t index = (x1 + j) + page * DEVICE_X;
//                 uint8_t fb_byte = framebuffer[index];
//                 uint8_t bit = (fb_byte >> (i + bit_offset)) & 1;
//                 buffpxs[i] |= (bit << j);
//             }
//         }
//     }

    // * VERTICAL
    // void Setpxs(uint8_t x, uint8_t y, const uint8_t* bitmap, uint8_t flash) {
    //     uint16_t index = x + (y / 8) * DEVICE_X;

    //     uint8_t buffer[SIZESYM] = {};

    //     for (uint8_t i = 0; i < SIZESYM; i++) {
    //         buffer[i] = (flash) ? pgm_read_byte(&bitmap[i]) : bitmap[i];
    //     }

    //     for (uint8_t j = 0; j < 8; j++) {
    //         for (uint8_t i = 0; i < SIZESYM; i++) {

    //             uint8_t bit = (buffer[i] >> j) & 1;

    //             uint8_t bitpos = (i + (y % 8)) % 8;

    //             if (bit == 1) {
    //                 framebuffer[index] |= (1 << bitpos);
    //             } else {
    //                 framebuffer[index] &= ~(1 << bitpos);
    //             }
    //         }
    //         index++;
    //     }
    // }


    // * HORIZONTAL
//     void Setpxs(uint8_t x, uint8_t y, const uint8_t* bitmap, uint8_t flash) {
//         uint16_t index = x + (y / 8) * DEVICE_X;

//         uint8_t buffer[SIZESYM] = {};

//         for (uint8_t i = 0; i < SIZESYM; i++) {
//             buffer[i] = (flash) ? pgm_read_byte(&bitmap[i]) : bitmap[i];
//         }

//         for (uint8_t j = 0; j < SIZESYM; j++) {
//             framebuffer[index] = buffer[j];
//             index++;
//         }
//     }

//     void Setpixel(uint8_t x, uint8_t y, uint8_t stat) {
//         uint16_t index = x + (y / 8) * DEVICE_X;
//         uint8_t mask = 1 << (y % 8);

//         if (stat) {
//             framebuffer[index] |= mask;
//         } else {
//             framebuffer[index] &= ~mask;
//         }
//     }

//     void clear() {
//         for (uint8_t &i : framebuffer) {
//             i = 0;
//         }
//         ToVRAM();
//     }
// }