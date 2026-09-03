#pragma once

#include "pgmspace.h"
#include "TextHelper.h"

#define MAX_WIDTH 8 // You can change this but not smaller than current fonts

struct Glyph {
    char ch;
    uint8_t data[MAX_WIDTH];
    uint8_t len;
};

struct Font {
    const Glyph* symbols;
    uint16_t NUMSYMBOLS; // ! 255
};

struct CursorS {
    uint8_t xCur = 0;
    uint8_t yCur = 0;
};

// 25.08.2026 Спустя 2 недели или 3 вернулся для рефакторинга мощного

template <typename Driver>
class Monitor {
    private:
        static_assert(Driver::width > 0);
        static_assert(Driver::height > 0);

        using framebyte = typename Driver::frame;

        static constexpr size_t SCREENBYTES = (Driver::width * Driver::height) / 8;

        framebyte framebuffer[SCREENBYTES] = {};

        void init() {
            Driver::initf();
        }

        void sendcmd(uint8_t cmd) {
            Driver::sendcmd(cmd);
        }

    public:
        
        uint8_t width = Driver::width;
        uint8_t height = Driver::height;

        // * 0
        class hardware {
            Monitor& parent;

            uint16_t index(uint8_t x,uint8_t y) {return x + (y / 8) * Driver::width;}

            framebyte mask(uint8_t y) {return 1 << (y % 8);}

            public:
                hardware(Monitor& m) : parent(m) {};

                // 0-3
                void rotate(uint8_t rot) {
                    Driver::rotate(rot);
                }

                void ToVRAM() {
                    Driver::ToVRAM(parent.framebuffer,parent.SCREENBYTES);
                }

                void begin() {
                    parent.init();
                    clear();
                }

                // Only cleans framebuffer, not VRAM
                void clearBUFF() {
                    auto& fb = parent.framebuffer;

                    for (uint8_t &i : fb) {
                        i = 0;
                    }
                }

                // To clear framebuffer use clearVRAM()
                void clear() {
                    auto& fb = parent.framebuffer;

                    for (uint8_t &i : fb) {
                        i = 0;
                    }
                    ToVRAM();
                }

                void Setpixel(uint8_t x, uint8_t y, uint8_t stat = 1) {
                    auto& fb = parent.framebuffer;

                    if (stat) {
                        fb[index(x,y)] |= mask(y);
                    } else {
                        fb[index(x,y)] &= ~mask(y);
                    }
                }

                framebyte Getpixel(uint8_t x, uint8_t y) {
                    auto& fb = parent.framebuffer;

                    return fb[index(x,y)];
                }

                // Совместимо с ThreeD
                // Алгоритм брезенхема / Линия простая
                void SetLine(int x1, int y1, int x2, int y2, uint8_t Color = 1) {
                    auto& fb = parent.framebuffer;

                    if (x1 == x2 || y1 == y2) { // Simple line
                        uint8_t& one = x1 == x2 ? y1 : x1;
                        uint8_t& two = x1 == x2 ? y2 : x2;

                        for (;one != two;one++) {
                            fb[index(x1,y1)] = mask(y1);
                        }
                        return;
                    }

                    int dx = abs(x2 - x1);
                    int dy = abs(y2 - y1);

                    int sx = x1 < x2 ? 1 : -1;
                    int sy = y1 < y2 ? 1 : -1;

                    int error = dx - dy;

                    while (true) {
                        if (Color) {
                            fb[index(x1, y1)] |= mask(y1);
                        } else {
                            fb[index(x1, y1)] &= ~mask(y1);
                        }

                        if (x1 == x2 && y1 == y2) break;

                        int e2 = 2 * error;

                        if (e2 > -dy) {
                            error -= dy;
                            x1 += sx;
                        }

                        if (e2 < dx) {
                            error += dx;
                            y1 += sy;
                        }
                    }
                }

                // Color 0-1, Inversion 2
                void Fill(uint8_t x1, uint8_t y1,uint8_t x2,uint8_t y2,uint8_t color = 1) {
                    auto& fb = parent.framebuffer;

                    for (;x1 <= x2; x1++) {
                        for (uint8_t y = y1;y <= y2;) {
                            uint16_t idx = index(x1,y);

                            if (((y%8) == 0) && (y2 - y >= 7)) {
                                if (color == 2) {
                                    fb[idx] = ~fb[idx]; // Invert
                                } else if (color) {
                                    fb[idx] = 0xFF;
                                } else {
                                    fb[idx] = 0x00;
                                }
                                y += 8; 
                            } else {
                                framebyte msk = mask(y); 
                                if (color == 2) {
                                    fb[idx] = fb[idx] ^ msk; // Invert
                                } else if (color) {
                                    fb[idx] |= msk;
                                } else {
                                    fb[idx] &= ~msk;
                                }
                                y++;
                            }
                        }
                    }
                }

                // Uses for font
                void Setpxs(uint8_t x, uint8_t y, const uint8_t* bitmap, uint8_t SIZE,bool rotate = false) {
                    auto& fb = parent.framebuffer;

                    uint16_t idx = index(x,y);

                    if (rotate) {
                        // Rotated
                        for (uint8_t j = 0; j < 8; j++) {
                            for (uint8_t i = 0; i < SIZE; i++) {

                                uint8_t bit = (bitmap[i] >> j) & 1;

                                uint8_t bitpos = (i + (y % 8)) % 8;

                                if (bit) {
                                    fb[idx] |= (1 << bitpos);
                                } else {
                                    fb[idx] &= ~(1 << bitpos);
                                }
                            }
                            idx++;
                        }
                    } else {
                        // Default
                        uint8_t shift = y % 8;

                        for (uint8_t j = 0; j < SIZE; j++) {
                            fb[idx] |= bitmap[j] << shift;
                            idx++;
                        }

                        if (shift != 0) {
                            idx = index(x,y+8); // Если не умешяется

                            for (uint8_t j = 0; j < SIZE; j++) {
                                fb[idx] |= bitmap[j] >> (8 - shift);
                                idx++;
                            }
                        }
                    }
                }
        };
        // * 1
        class display {
            Monitor& parent;
            public:
                display(Monitor& m) : parent(m) {};

                CursorS Cur; // 28.07.26 Я сделал в разы ООП

                void inline SetCursor(uint8_t xCursor, uint8_t yCursor) {
                    Cur.xCur = xCursor;
                    Cur.yCur = yCursor;
                }

                // void inline Rotate(bool x = false, bool y = false) {
                //     if (x) parent.sendcmd(Driver::rotate__); else parent.sendcmd(Driver::rotate__X);
                //     if (y) parent.sendcmd(Driver::rotate_I); else parent.sendcmd(Driver::rotate_IX);
                // }

                // Просто вывод для понимания как отображается
                // void inline debug() {

                // }

                void inline SetRectangle(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2, bool fill = false) {
                    parent.Hardware.Fill(x1++,y1++,x2--,y2--,1);
                    if (!fill) parent.Hardware.Fill(x1,y1,x2,y2,0);
                }

                // Returns how many text width owned
                uint8_t Text(STRING text,Font& font, CursorS& cursorchik, bool rotate = false) {
                    uint8_t width = 0;

                    uint8_t& main_axis = rotate ? cursorchik.yCur : cursorchik.xCur;
                    uint8_t& side_axis = rotate ? cursorchik.xCur : cursorchik.yCur;
                    uint8_t max_limit = rotate ? Driver::height : Driver::width;

                    for (uint8_t i = 0; text[i] != 0; i++) {
                        const Glyph* glyph = nullptr;

                        for (uint8_t j = 0; j < font.NUMSYMBOLS; j++) { // Find char in bitmap
                            char curent_ch = font.symbols[j].ch;
                            if (curent_ch == text[i]) {
                                glyph = &font.symbols[j];
                                break;
                            }
                        }

                        if (glyph == nullptr) return width;

                        if (main_axis+glyph->len > max_limit) {
                            side_axis += 8 + 1; // 8 bits + 1 zazor // NOTE Хардкод для шрифтов больше 8 пикселей
                            main_axis = 0;
                        }

                        parent.Hardware.Setpxs(cursorchik.xCur,cursorchik.yCur,glyph->data,glyph->len,rotate);

                        main_axis += glyph->len+1;
                        width += glyph->len+1;
                    }
                    return width;
                }
        };
        
        Monitor() : Hardware(*this), Display(*this) {}

        hardware Hardware;

        display Display;
};

///

struct Vec3 {
    float x,y,z;

    // 26.08.26 Впервые делаю такое

    Vec3& operator+=(const Vec3& b) {
        x += b.x; y += b.y; z += b.z;
        return *this;
    }
};

struct Vec2 {uint8_t x,y;};

// 25.08.2026. Изучил 26 Сделал
template <auto& Gfx>
class ThreeD {
    Vec2 nullvec2 = {0,0};

    // Эти функции это прототип пока моей идеи чтобы под любое железо работало
    void setpx(uint8_t x,uint8_t y) {
        Gfx.Hardware.Setpixel(x,y);
    }

    void setline(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2) {
        Gfx.Hardware.SetLine(
            x1, y1,
            x2, y2
        );
    }

    public:

        struct Model {
            const Vec3* points; 
            const uint8_t psize;

            const uint8_t* lines;
            const uint8_t lsize;

            float& angleX;
            float& angleY;
            float& angleZ;
        };

        struct Render {
            Vec3 crd;
            uint8_t distrender;
            float scale;

            uint8_t X;
            uint8_t Y;
        };

        // sin y
        // cos x

        // Понял синусы и косинусы за день и ебнул либу 3д

        Vec3 rotateX(const Vec3& crd,float angle) {
            Vec3 rtrn;
            rtrn.x = crd.x; // Поворот вокруг X
            rtrn.y = crd.y * cos(angle) - crd.z * sin(angle);
            rtrn.z = crd.y * sin(angle) + crd.z * cos(angle);
            return rtrn;
        }

        Vec3 rotateY(const Vec3& crd,float angle) {
            Vec3 rtrn;
            rtrn.x = crd.x * cos(angle) - crd.z * sin(angle);
            rtrn.y = crd.y; // Поворот вокруг Y
            rtrn.z = crd.x * sin(angle) + crd.z * cos(angle);
            return rtrn;
        }

        Vec3 rotateZ(const Vec3& crd,float angle) {
            Vec3 rtrn;
            rtrn.x = crd.x * cos(angle) - crd.y * sin(angle);
            rtrn.y = crd.x * sin(angle) + crd.y * cos(angle); 
            rtrn.z = crd.z; // Поворот вокруг Z
            return rtrn;
        }

        /// @brief 
        /// @param crd Координаты точки в 3D
        /// @param distrender Если меньше этого числа, не будет отрисовка
        /// @param scale Больше - Больше модель
        /// @return Возвращает nullvec2 если не проходит distrender
        Vec2 project(Vec3 crd,uint8_t distrender,float scale,uint8_t X,uint8_t Y) {
            if (crd.z >= distrender) {
                uint8_t screenX = X + ((crd.x * scale) / crd.z);
                uint8_t screenY = Y - ((crd.y * scale) / crd.z);
                return {screenX,screenY};
            }
            return nullvec2;
        }

        // TODO Хардкод в том что если оба числа 0 значит либо там реально пиксель либо близко к камере

        void setlines(Vec2* points,const uint8_t* lines,const uint8_t lsize) {
            for (uint8_t i = 0; i < lsize; i++) {
                uint8_t a = lines[i * 2];
                uint8_t b = lines[i * 2 + 1];
                
                if (points[a].x != nullvec2.x && points[a].y != nullvec2.y) {
                    setline(
                        points[a].x, points[a].y,
                        points[b].x, points[b].y
                    );
                }
            }
        }

        // Wireframe
        void model(Model object,Render render) {
            Vec2 points[object.psize] = {}; // Хранение точек для отрисовки линий

            for (uint8_t i = 0; i < object.psize ;i++) {
                Vec3 point = {
                    object.points[i].x,
                    object.points[i].y,
                    object.points[i].z
                };

                point = rotateX(point,object.angleX);
                point = rotateY(point,object.angleY);
                point = rotateZ(point,object.angleZ);

                point += render.crd;

                points[i] = project(point,render.distrender,render.scale,render.X,render.Y); // Перевод в 2D
                setpx(points[i].x,points[i].y); // Отрисовка точек
            }

            setlines(points,object.lines,object.lsize); // Отрисовка линий
        }
};
