#include "TextHelper.h"
#include "Graphics.h"

struct punct;

struct page {
    punct** puncts;
};

struct punct {
    STRING name;
    page* next;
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

    void menu(page* Startpage,Font& font) {
        
    }    
};