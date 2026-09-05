#include "FastSerial.h"
#include "Delay.h"
#include "Graphics.h"
#include "Fonts.h"
#include "ssd1306.h"

// #define BLUE_LEVO 3
// #define BLUE_PRAVO 4
// #define RED_LEVO 5
// #define RED_PRAVO 6

// #define TRIG 8
// #define ECHO 

// Шрифт
// Font<Glyph> DefFont = { symbols, NUMSYMBOLS, SIZESYM};

// Monitor<ssd1306cfg,Wire> OLED;

// // UART serial;

// class terminal {
//     char buffer[20] = {};

//     public:

//     STATICEXPR char* cmds[] = {
//         "setpx",
//     };

//     void unkwn(char* text) {
//         FS::print("Unknown command: ");
//         FS::println((const char*)text);
//     }

//     void noargs() {
//         FS::println("Not full args");
//     }

//     void inputfun() {
//         std::fillm<char,char>(buffer,20,0x00);
//         FS::stockread(buffer,20);
//         char** tokens = TxT::lexer(buffer);

//         uint8_t cmdn = 255;
//         for (uint8_t i = 0; i < sizeof(cmds) / sizeof(cmds[0]) ;i++) {
//             if (strcmp(tokens[0],cmds[i]) == 0) {
//                 cmdn = i;
//                 break;
//             }
//         }

//         switch (cmdn) {
//             case 0:
//                 if (tokens[1] != nullptr || tokens[2] != nullptr) {
//                     FS::print("Set px on ");
//                     FS::print(tokens[1]);
//                     FS::write(' ');
//                     FS::println(tokens[2]);

//                     OLED.Hardware.Setpixel(TxT::tonum(tokens[1]),TxT::tonum(tokens[2]),1);
//                     OLED.Hardware.ToVRAM();
//                 } else {
//                     noargs();
//                 }
//                 break;

//             default:
//                 unkwn(buffer);
//                 break;
//         }
//     }
// };

// volatile uint8_t brightness = 5;  // 0-100 процентов яркости
// volatile uint8_t counter = 0;

// void led() {
//     counter++;
//     if (counter >= 100) counter = 0;
    
//     Pin::write(BUILTIN_LED, counter > brightness);
// }

// PSR psr;

// extern "C" void setup() {
//     FastSerial::begin<9600>();
// }

// extern "C" void loop() {
//     FastSerial::println(psr.random());
//     delay_ms(1000);
// }

// #include "WiFi.h"

// const char HTMLindex[] = "<html>ESP8266 Привет от вовчика</html>";

// const char HTMLabout[] = "<html>Вовчик я</html>";

// void index(tcp_pcb* pcb,char* req) {
//     http_send(pcb,HTMLindex);
// }

// void about(tcp_pcb* pcb,char* req) {
//     http_send(pcb,HTMLabout);
// }

// unsigned char blink_bin[] = {
//   0x0c, 0x94, 0x34, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00,
//   0x0c, 0x94, 0x3e, 0x00, 0x0c, 0x94, 0x3e, 0x00, 0x11, 0x24, 0x1f, 0xbe,
//   0xcf, 0xef, 0xd8, 0xe0, 0xde, 0xbf, 0xcd, 0xbf, 0x0e, 0x94, 0x40, 0x00,
//   0x0c, 0x94, 0x4f, 0x00, 0x0c, 0x94, 0x00, 0x00, 0x25, 0x9a, 0x90, 0xe2,
//   0x85, 0xb1, 0x89, 0x27, 0x85, 0xb9, 0x2f, 0xef, 0x39, 0xe6, 0x88, 0xe1,
//   0x21, 0x50, 0x30, 0x40, 0x80, 0x40, 0xe1, 0xf7, 0x00, 0xc0, 0x00, 0x00,
//   0xf3, 0xcf, 0xf8, 0x94, 0xff, 0xcf
// };

// unsigned char firmware_bin[] = {
//   0x0c, 0x94, 0x34, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c,
//   0x0c, 0x94, 0x46, 0x3c, 0x0c, 0x94, 0x46, 0x3c, 0x11, 0x24, 0x1f, 0xbe,
//   0xcf, 0xef, 0xd8, 0xe0, 0xde, 0xbf, 0xcd, 0xbf, 0x21, 0xe0, 0xa0, 0xe0,
//   0xb1, 0xe0, 0x01, 0xc0, 0x1d, 0x92, 0xa2, 0x38, 0xb2, 0x07, 0xe1, 0xf7,
//   0x0e, 0x94, 0x02, 0x3d, 0x0c, 0x94, 0x58, 0x3d, 0x0c, 0x94, 0x00, 0x3c,
//   0x90, 0x91, 0xc0, 0x00, 0x95, 0xff, 0xfc, 0xcf, 0x80, 0x93, 0xc6, 0x00,
//   0x08, 0x95, 0xcf, 0x93, 0xdf, 0x93, 0x4f, 0xb7, 0xf8, 0x94, 0x23, 0xe0,
//   0xfc, 0x01, 0x20, 0x93, 0x57, 0x00, 0xe8, 0x95, 0x07, 0xb6, 0x00, 0xfc,
//   0xfd, 0xcf, 0xeb, 0x01, 0xc0, 0x58, 0xdf, 0x4f, 0xdb, 0x01, 0x51, 0xe0,
//   0xbc, 0x01, 0x6a, 0x1b, 0x7b, 0x0b, 0xfb, 0x01, 0xea, 0x0f, 0xfb, 0x1f,
//   0x11, 0x96, 0x2c, 0x91, 0x11, 0x97, 0x3c, 0x91, 0x23, 0x27, 0x32, 0x27,
//   0x23, 0x27, 0x09, 0x01, 0x50, 0x93, 0x57, 0x00, 0xe8, 0x95, 0x11, 0x24,
//   0x12, 0x96, 0xca, 0x17, 0xdb, 0x07, 0x69, 0xf7, 0x25, 0xe0, 0xfc, 0x01,
//   0x20, 0x93, 0x57, 0x00, 0xe8, 0x95, 0x07, 0xb6, 0x00, 0xfc, 0xfd, 0xcf,
//   0x81, 0xe1, 0x80, 0x93, 0x57, 0x00, 0xe8, 0x95, 0x4f, 0xbf, 0xdf, 0x91,
//   0xcf, 0x91, 0x08, 0x95, 0x80, 0x91, 0xc0, 0x00, 0x87, 0xff, 0xfc, 0xcf,
//   0x80, 0x91, 0xc6, 0x00, 0x08, 0x95, 0xcf, 0x93, 0x0e, 0x94, 0x86, 0x3c,
//   0xc8, 0x2f, 0x80, 0x32, 0x39, 0xf4, 0x84, 0xe1, 0x0e, 0x94, 0x48, 0x3c,
//   0x80, 0xe1, 0xcf, 0x91, 0x0c, 0x94, 0x48, 0x3c, 0x8e, 0xee, 0x0e, 0x94,
//   0x48, 0x3c, 0x8c, 0x2f, 0xf8, 0xcf, 0x0f, 0x93, 0x1f, 0x93, 0xcf, 0x93,
//   0x80, 0x35, 0xc1, 0xf1, 0x30, 0xf4, 0x80, 0x33, 0xa9, 0xf1, 0x81, 0x34,
//   0x79, 0xf0, 0x85, 0xe1, 0x21, 0xc0, 0x85, 0x35, 0x11, 0xf1, 0x84, 0x36,
//   0x89, 0xf1, 0x81, 0x35, 0xc1, 0xf7, 0x0e, 0x94, 0x8d, 0x3c, 0x81, 0xe0,
//   0xcf, 0x91, 0x1f, 0x91, 0x0f, 0x91, 0x08, 0x95, 0x0e, 0x94, 0x86, 0x3c,
//   0xc1, 0xe0, 0x81, 0x38, 0x21, 0xf0, 0xc7, 0xe3, 0x83, 0x39, 0x09, 0xf0,
//   0xc0, 0xe0, 0x0e, 0x94, 0x86, 0x3c, 0x80, 0x32, 0xc9, 0xf4, 0x84, 0xe1,
//   0x0e, 0x94, 0x48, 0x3c, 0x8c, 0x2f, 0x0e, 0x94, 0x48, 0x3c, 0x80, 0xe1,
//   0x0e, 0x94, 0x48, 0x3c, 0x0f, 0xc0, 0x0e, 0x94, 0x86, 0x3c, 0xc8, 0x2f,
//   0x0e, 0x94, 0x86, 0x3c, 0x98, 0x2f, 0x8c, 0x2f, 0x88, 0x0f, 0x99, 0x1f,
//   0x90, 0x93, 0x01, 0x01, 0x80, 0x93, 0x00, 0x01, 0x0e, 0x94, 0x8d, 0x3c,
//   0x80, 0xe0, 0xd4, 0xcf, 0x0e, 0x94, 0x86, 0x3c, 0x0e, 0x94, 0x86, 0x3c,
//   0x0e, 0x94, 0x86, 0x3c, 0x86, 0x34, 0x59, 0xf4, 0x02, 0xe0, 0x11, 0xe0,
//   0xc0, 0xe0, 0x0e, 0x94, 0x86, 0x3c, 0xf8, 0x01, 0x81, 0x93, 0x8f, 0x01,
//   0xcf, 0x5f, 0xc0, 0x38, 0xc1, 0xf7, 0x0e, 0x94, 0x86, 0x3c, 0x80, 0x32,
//   0x09, 0xf0, 0xb1, 0xcf, 0x62, 0xe0, 0x71, 0xe0, 0x80, 0x91, 0x00, 0x01,
//   0x90, 0x91, 0x01, 0x01, 0x0e, 0x94, 0x4f, 0x3c, 0x84, 0xe1, 0xc7, 0xcf,
//   0x80, 0x91, 0xc0, 0x00, 0x82, 0x60, 0x80, 0x93, 0xc0, 0x00, 0x10, 0x92,
//   0xc5, 0x00, 0x80, 0xe1, 0x80, 0x93, 0xc4, 0x00, 0x88, 0xe1, 0x80, 0x93,
//   0xc1, 0x00, 0x86, 0xe0, 0x80, 0x93, 0xc2, 0x00, 0x25, 0x9a, 0x30, 0xe0,
//   0x20, 0xe0, 0xef, 0xe0, 0xf0, 0xe0, 0x40, 0xe2, 0x8f, 0xe3, 0x9c, 0xe9,
//   0x01, 0x97, 0xf1, 0xf7, 0x00, 0xc0, 0x00, 0x00, 0xc9, 0x01, 0xbf, 0x01,
//   0x0e, 0x94, 0x44, 0x3d, 0x89, 0x2b, 0x19, 0xf4, 0x85, 0xb1, 0x84, 0x27,
//   0x85, 0xb9, 0x80, 0x91, 0xc0, 0x00, 0x87, 0xfd, 0x0a, 0xc0, 0x2f, 0x5f,
//   0x3f, 0x4f, 0x26, 0x39, 0x31, 0x05, 0x41, 0xf7, 0x2d, 0x98, 0x10, 0x92,
//   0xc1, 0x00, 0x0c, 0x94, 0x00, 0x00, 0x80, 0x91, 0xc0, 0x00, 0x87, 0xff,
//   0xfc, 0xcf, 0x80, 0x91, 0xc6, 0x00, 0x0e, 0x94, 0x9f, 0x3c, 0x88, 0x23,
//   0xb1, 0xf3, 0x2d, 0x98, 0x10, 0x92, 0xc1, 0x00, 0x0c, 0x94, 0x00, 0x00,
//   0xaa, 0x1b, 0xbb, 0x1b, 0x51, 0xe1, 0x07, 0xc0, 0xaa, 0x1f, 0xbb, 0x1f,
//   0xa6, 0x17, 0xb7, 0x07, 0x10, 0xf0, 0xa6, 0x1b, 0xb7, 0x0b, 0x88, 0x1f,
//   0x99, 0x1f, 0x5a, 0x95, 0xa9, 0xf7, 0x80, 0x95, 0x90, 0x95, 0xbc, 0x01,
//   0xcd, 0x01, 0x08, 0x95, 0xf8, 0x94, 0xff, 0xcf
// };
// unsigned int firmware_bin_len = 692;

Monitor<ssd1306driver> OLED;

#include "Menu.h"

Menu<OLED> menu;

bool status = false;

extern page Test;

punct startpool[] = {
    {.button = {.name = "MENU",.next = &Test,.func = NULL}},
    {.switcher = {.on = "AAA",.off = "A",.status = &status}}
};

punct* startp[] = {&startpool[0],&startpool[1],NULL};

page Start = {
    .puncts = startp
};

punct testpool[] = {
    {.button = {.name = "AAA",.next = &Start,.func = NULL}}
};

punct* testp[] = {&testpool[0],NULL};

page Test = {
    .puncts = testp
};

extern "C" void setup() {
    FastSerial::begin<9600,1>();
    // OLED.Hardware.begin();
    // OLED.Hardware.rotate(1);
    // Pin::direction(D5,INPUT_PULLUP);
    Pin::direction(D6,INPUT_PULLUP);
    // Pin::direction(D7,INPUT_PULLUP);

    Pin::direction(BUILTIN_LED,OUTPUT);

    // menu.menu_init(&Start);

    // ir.init();

    wifi_station_disconnect();
}

MenuAction readSerialInput() {
    if (!FS::available()) return MenuAction::None;

    char c = FS::read();
    
    if (c == '\r' || c == '\n' || c == ' ') {
        return MenuAction::None;
    }

    if (c == 'w') return MenuAction::Up;
    if (c == 's') return MenuAction::Down;
    if (c == 'd') return MenuAction::Enter;
    
    return MenuAction::None;
}

extern "C" void loop() {
    // menu.menu_loop(&Start,TempleOSfont,readSerialInput);
    delay_ms(1000);

    Pin::write(BUILTIN_LED,0);

    // ir.sendNEC(0x20DF10EF);

    Pin::write(BUILTIN_LED,1);
}

// ThreeD<OLED> Three;

// float angleX = 0;
// float angleY = 0;
// float angleZ = 0;

// const Vec3 points[8] = {
//     {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
//     {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}
// };

// const uint8_t lines[12][2] = {
//     {0,1},{1,2},{2,3},{3,0},
//     {4,5},{5,6},{6,7},{7,4},

//     {0,4},{1,5},{2,6},{3,7}
// };

// ThreeD<OLED>::Model cube = {
//     points,
//     8,

//     lines[0],
//     12,

//     angleX,
//     angleY,
//     angleZ
// };

// ThreeD<OLED>::Render settings = {
//     {0,0,20},
//     10,
//     100,

//     64,
//     16
// };

// void keys() {
//     if (!FastSerial::available()) return;

//     uint8_t byte = FastSerial::read();

//     switch (byte) {
//         case 'w':
//             angleY += 0.5;
//             break;
//         case 'a':
//             angleX -= 0.5;
//             break;
//         case 's':
//             angleY -= 0.5;
//             break;
//         case 'd':
//             angleX += 0.5;
//             break;
//     }
//     Three.model(cube,settings);
// }

// extern "C" void setup() {
//     FastSerial::begin<9600,true>();
//     OLED.Hardware.begin();

//     intr::setattach(ETS::UART,keys,{.uart = 
//         {
//             .intb = (1 << 8),
//             .conf = UART_RX_TOUT_EN | (UART_RX_TOUT_THRHD << 24),
//         }
//     });
// }

// extern "C" void loop() {
//     OLED.Hardware.clearVRAM();

//     Three.model(cube,settings);

//     // angleX += 0.05;
//     // // angleY += 0.10;
//     // angleZ += 0.10;

//     OLED.Hardware.ToVRAM();
//     delay_ms(1);
// }

// 0
//3 1
// 2

// extern int __heap_start; 
// extern int *__brkval;

// uint16_t ram() {
//     int v;
//     int *heap_end = (__brkval == 0) ? &__heap_start : __brkval;
//     return (int)&v - (int)heap_end;
// }

// void fun(uint8_t action) {
//     static char chose = 0;
//     switch (action) {
//         case 0: {
//             char target_char = ((chose % 25) + 'A');
//             char text[2] = { target_char, '\0'};
//             OLED.Display.Text(text, DefFont, OLED.Display.Cur, -9);
//             break;
//         }
//         case 1:
//             chose++;
//             break;
//     }
// }

// void HCSRO4() {
//     Pin<TRIG>::SetStatus(0);
//     delay_us(2);
//     Pin<TRIG>::SetStatus(1);
//     delay_us(10);
//     Pin<TRIG>::SetStatus(0);
// }

// enum class figures : uint8_t {
//     BLOCK,
//     PIMPA,
//     CUBE,
//     CUBISHE
// };

// template <uint8_t X,uint8_t Y,uint8_t sizepx = 2>
// class TETRIS {

//     static constexpr uint16_t size = (X*Y)/8;

//     uint8_t POLE[size] = {};
//     public:

//         enum tet : uint8_t {
//             CLEAR,
//             DRAW,
//             CHECK
//         };

//         struct figstatus {
//             bool canPlace = true;
//             bool down = true;
//         };

//         // TETRIS() {POLE[1] = 0xFF;}
        
//         bool getcell(uint8_t row, uint8_t col) {
//             uint8_t BIT = row*Y+col;
//             return (POLE[BIT/8] >> (BIT % 8)) & 1;
//         }

//         void setcell(uint8_t row, uint8_t col,bool state = true) {
//             uint8_t BIT = row*Y+col;
//             if (state) {
//                 POLE[BIT/8] |= (1 << BIT % 8);
//             } else {
//                 POLE[BIT/8] &= ~(1 << BIT % 8);
//             }
//         }

//         void draw(uint8_t x,uint8_t y,bool ramka = true) {
            
//             if (ramka) OLED.Display.SetRectangle(x-1,y-1,x+X*sizepx,y+Y*sizepx);
//             for (uint8_t row = 0;row < X;row++) {
//                 for (uint8_t col = 0;col < Y;col++) {

//                     bool color = getcell(row,col);

//                     uint16_t px = x + row * sizepx;
//                     uint16_t py = y + col * sizepx;

//                     OLED.Hardware.Fill(
//                         px,py,
//                         px+(sizepx-1),py+(sizepx-1),
//                         color
//                     );
//                 }
//             }
//         }

//         void clear() {
//             for (uint8_t row = 0;row < X;row++) {
//                 for (uint8_t col = 0;col < Y;col++) {
//                     setcell(row,col,0);
//                 }
//             }
//         }

//         void _figure(uint8_t row, uint8_t col,const char (&offsets)[4][4][2], uint8_t rotate,bool& canPlace,bool& down, uint8_t color) {
//             for (uint8_t i = 0; i < 4 ; i++) {
//                 if (row + offsets[rotate][i][0]>X-1 || row + offsets[rotate][i][0]<0) canPlace = false;
//                 if (col + offsets[rotate][i][1]>Y-1 || col + offsets[rotate][i][1]<0) canPlace = false;
//                 // if (getcell(row + offsets[rotate][i][0],col + offsets[rotate][i][1])) canPlace = false;
//             }

//             if (canPlace && color != tet::CHECK) {
//                 for (uint8_t i = 0;i<4;i++) {
//                     setcell(row + offsets[rotate][i][0],col + offsets[rotate][i][1],color);
//                 }
//             }

//             // Проверка чтобы не париться с массивом внешне
//             for (uint8_t i = 0; i < 4 ; i++) {
//                 if (getcell((row + offsets[rotate][i][0]) - 1,col + offsets[rotate][i][1])) down = false;
//             }
//         }

//         figstatus figure(uint8_t row, uint8_t col, figures num, uint8_t rotate = 0,uint8_t color = 1) {
//             figstatus fig;
//             switch (num) {
//                 case figures::BLOCK :
//                     // 1
//                     if (!getcell(row,col)) {
//                         setcell(row,col);
//                         fig.down = !getcell(--row,col);
//                     }
//                     break;
//                 case figures::PIMPA :
//                     // 1
//                     // 1 1
//                     // 1

//                     const char offsets[4][4][2] = {
//                         {{0,0},{1,0},{1,1},{2,0}}, // 0
//                         {{0,0},{0,1},{1,1},{0,2}}, // 1
//                         {{0,0},{1,0},{1,-1},{2,0}}, // 2
//                         {{0,0},{0,1},{-1,1},{0,2}} // 3
//                     };

//                     _figure(row,col,offsets,rotate,fig.canPlace,fig.down,color);
//                     break;
//             }

//             return fig;
//         }
        
//         bool physic(uint8_t Xdef, uint8_t Ydef, figures num,uint8_t& rotate,uint8_t howrotate = 0, uint8_t howY = 0) {
//             static uint8_t figureX = Xdef;
//             static uint8_t figureY = Ydef;
//             bool new = false;

//             if (figureX <= 0) figureX = Xdef,figureY = Ydef;

//             uint8_t rotated = (rotate+howrotate) % 4;

//             // Функция возвращает что снизу фигуры и ее блоков
//             // Тут rotate для того чтобы очищать прошлый поворот и ПОТОМ уже рисовать новый поворот
//             if (!figure(figureX,figureY,num,rotate,tet::CLEAR).down) {
//                 figure(figureX,figureY,num,rotated,tet::DRAW);
//                 rotated = 0;
//                 figureX = Xdef;
//                 figureY = Ydef;
//                 new = true;
//                 figure(figureX,figureY,num,rotated,tet::DRAW);
//             } else {
//                 // Если нельзя поставить
//                 if (figure(figureX-1,figureY+howY,num,rotated,tet::CHECK).canPlace) {
//                     figureY += howY;
//                 } else {
//                     rotated = rotate;
//                 }
//                 figure(figureX,figureY,num,rotated,tet::CLEAR);
//                 figure(--figureX,figureY,num,rotated,tet::DRAW);
//             }
//             rotate = rotated;

//             return new;
//         }

//         bool fullcollumn(uint8_t row) {
//             for (uint8_t i = 0; i < Y; i++) {
//                 if (!getcell(row,i)) return false;
//             }

//             for (uint8_t i = 0; i < Y; i++) {
//                 setcell(row,i,0);
//             }
//             return true;
//         }

//         uint8_t checkcollms() {
//             uint8_t colms = 0;
//             for (uint8_t row = 0; row < X; row++) {
//                 colms += fullcollumn(row);
//             }
//             return colms;
//         }
// };

// TETRIS<20,10> Tetris;

// int main() {
    // Pin<BLUE_LEVO>::Settings::IN();
    // Pin<BLUE_LEVO>::Settings::PULLUP();
    // Pin<RED_LEVO>::Settings::IN();
    // Pin<RED_LEVO>::Settings::PULLUP();
    // Pin<RED_PRAVO>::Settings::IN();
    // Pin<RED_PRAVO>::Settings::PULLUP();
    // Pin<TRIG>::Settings::OUT();
    // Pin<ECHO>::Settings::IN();
    // FastSerial::begin<9600,true>();
    // rng::init(0);
    // OLED.Display.Text("1234567890AB", DefFont,OLED.Display.Cur);
    // OLED.Hardware.Fill(60,16,90,20);
    // OLED.Hardware.SetLine(60,16,90,16);
    // OLED.Display.SetRectangle(60,14,62,16,1);
    // OLED.Display.SetRectangle(60,14,62,16,1);
    // OLED.Hardware.ToVRAM();

    // const uint8_t inv[] = {0xFF,0xFF,0xFF};

    // gfx::Setpxs(0,0,rng::rng(48,57));
    // xCur = 0;
    // yCur = 0;
    // UI::Text("ABCDFGHIJKLMNOPQRSTUVWXYZ",&xCur,&yCur,9);

    // gfx::ToVRAM();
    // uint8_t tick = 0;
    // OLED.Display.SetCursor(120,0);
    // uint8_t buffer[10] = {};
    // bool x = false;

    // uint8_t rot = 0;
    // figures cur = figures::PIMPA;
    // while (1) {
        // if (!Pin<BLUE_LEVO>::GetStatus()) FastSerial::println("NOVAYA VERSIYA PIN!!");
        // if (Pin<BLUE_PRAVO>::GetStatus()) FastSerial::print("Knopka sensor robotaet "),FastSerial::print(tick++),FastSerial::print(" ticks");
        // if (Pin<BLUE_PRAVO>::GetStatus()) fun(0);
        // FastSerial::print(ram());
        // btn::press(BLUE_PRAVO,fun,1);
        // btn::press(RED_PRAVO,gfx::clear);
        // if (FastSerial::available()) {
        //     // uint8_t byte = FastSerial::read();
        //     // OLED.Display.Text(TxT::totxt(byte),DefFont, OLED.Display.Cur,-9);
        //     FastSerial::stockread(buffer);
        //     OLED.Display.Text((const char*)buffer,DefFont, OLED.Display.Cur,-9);
        // }
        // HCSRO4();
        // long dur = Pin<ECHO>::pulsein(1,30000);
        // FastSerial::println((int)(dur));
        // static int old = 60;
        // int neww = ((dur % 2000) / 100) + 60;
        // OLED.Hardware.SetLine(60,16,old,16, 0);
        // OLED.Hardware.SetLine(60,16,neww,16);
        // old = neww;
        
        // OLED.Hardware.ToVRAM();



        // if (!Pin<BLUE_LEVO>::GetStatus()) {
        //     // Поворот
        //     if (Tetris.physic(15,5,cur,rot,1)) Tetris.checkcollms();
        // } else if (!Pin<RED_LEVO>::GetStatus()) {
        //     // Двигать налево
        //     if (Tetris.physic(15,5,cur,rot,0,-1)) Tetris.checkcollms();
        // } else if (!Pin<RED_PRAVO>::GetStatus()) {
        //     // Двигать направо
        //     if (Tetris.physic(15,5,cur,rot,0,1)) Tetris.checkcollms();
        // } else {
        //     // Ничего
        //     if (Tetris.physic(15,5,cur,rot)) Tetris.checkcollms();
        // }
        
        // Tetris.draw(44,6);
        // OLED.Hardware.ToVRAM();
        // delay_ms(1000);
//     }
// }