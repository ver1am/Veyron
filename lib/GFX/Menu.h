#include "TextHelper.h"
#include "Graphics.h"
#include "Pin.h"

struct punct;

struct page {
    punct** puncts;
};

struct punct {
    STRING name;
    page* next;
    void (*func)();
};

template <auto& Gfx>
class Menu {
    static uint8_t constexpr charh = 9;

    uint8_t text(STRING text,Font& font,uint8_t x,uint8_t y) {
        CursorS cur;
        cur.xCur = x;
        cur.yCur = y;
        return Gfx.Display.Text(text,font,cur);
    }

    void rectanglexor(uint8_t x1, uint8_t y1,uint8_t x2,uint8_t y2) {
        Gfx.Hardware.Fill(x1,y1,x2,y2,2);
    }

    void clear() {
        Gfx.Hardware.clearBUFF();
    }

    void tovram() {
        Gfx.Hardware.ToVRAM();
    }

    public:

    void select(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2) {
        rectanglexor(x1,y1,x2,y2);
    }

    page* press(page* PAGE,uint8_t select) {
        return PAGE->puncts[select]->next;
    }

    void selectanim(page* PAGE,Font& FONT,uint8_t punctfrom,uint8_t punctto,uint8_t timems = 100) {
        char operato = punctfrom > punctto ? -1 : 1;

        if (operato == 1) {
            for (short i = punctfrom * charh; i <= punctto * charh; i++) {
                drawpage(PAGE,FONT);
                select(0,i + 2 + (charh * punctfrom),16,i + 4 + (charh * punctfrom));
                tovram();
                delay_ms(timems / charh);
            }
        } else {
            for (short i = punctfrom * charh; i >= punctto * charh; i--) { // Fixed Bug in type
                drawpage(PAGE,FONT);
                select(0,i + 2 + (charh * punctto),16,i + 4 + (charh * punctto));
                tovram();
                delay_ms(timems / charh);
            }
        }
    }

    void drawpage(page* PAGE,Font& font) {
        clear();
        uint8_t height = 0;
        for (uint8_t i = 0; PAGE->puncts[i] != NULL;i++) {
            text(PAGE->puncts[i]->name,font,0,height);
            height += charh;
        }
    }

    void draw(page* PAGE,Font& font) {
        clear();
        drawpage(PAGE,font);
        select(0,2,16,4);
    }

    void menu(page* Startpage, Font& font, uint8_t pin_up, uint8_t pin_down, uint8_t pin_enter) {
        page* curr = Startpage;
        uint8_t idx = 0;
        uint8_t count = 0;
    
        while (curr->puncts[count]) count++;

        while (true) {
            drawpage(curr, font);
        
            for (uint8_t i = 0; i < 3; i++) {
                select(0, 2 + idx * charh, 16, 4 + idx * charh);
                tovram();
                delay_ms(150);
            }

            if (Pin::read(pin_up) && idx + 1 < count) {
                select(0, 2 + idx * charh, 16, 4 + idx * charh);
                tovram();
                selectanim(curr, font, idx, idx + 1);
                idx++;
            } 
            else if (Pin::read(pin_down) && idx > 0) {
                select(0, 2 + idx * charh, 16, 4 + idx * charh);
                tovram();
                selectanim(curr, font, idx, idx - 1);
                idx--;
            } 
            else if (Pin::read(pin_enter)) {
                if (curr->puncts[idx]->next == NULL) {
                    curr->puncts[idx]->func();
                } else {
                    curr = curr->puncts[idx]->next;
                    idx = 0;
                    count = 0;
                    while (curr->puncts[count]) count++;
                }
            }
        }
    }

};
