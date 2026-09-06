#include "TextHelper.h"
#include "Graphics.h"
#include "Pin.h"

struct punct;

struct page {
    punct** puncts;
};

struct switch_t {
    STRING on;
    STRING off;
    bool* status;
};

struct button_t {
    STRING name;
    page* next;
    void (*func)();
};

struct custom_t {

};

struct punct {
    union {
        switch_t switcher;
        button_t button;
    };
};

enum MenuAction {
    Up,
    Down,
    Enter,
    None
};

template <auto& Gfx>
class Menu {
    static uint8_t constexpr charh = 9;

    page* curr;
    uint8_t idx;
    uint8_t count;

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
            if (PAGE->puncts[i]->switcher.status != NULL) {
                STRING txt = *PAGE->puncts[i]->switcher.status ? PAGE->puncts[i]->switcher.on : PAGE->puncts[i]->switcher.off;
                text(txt,font,0,height);
            } else if (PAGE->puncts[i]->button.name != NULL) {
                text(PAGE->puncts[i]->button.name,font,0,height);
            }
            height += charh;
        }
    }

    void menu_init(page* Startpage) {
        curr = Startpage;
        idx = 0;
        count = 0;
        
        while (curr->puncts[count]) count++;
    }

    // call this in loop, u need menu_init before it
    void menu_loop(page* Startpage, Font& font, MenuAction (*get_action)()) {
        drawpage(curr, font);
        
        for (uint8_t i = 0; i < 3; i++) {
            select(0, 2 + idx * charh, 16, 4 + idx * charh);
            tovram();
            delay_ms(150);
        }

        MenuAction act = get_action();

        if (act == Up && idx + 1 < count) {
            select(0, 2 + idx * charh, 16, 4 + idx * charh);
            tovram();
            selectanim(curr, font, idx, idx + 1);
            idx++;
        } 
        else if (act == Down && idx > 0) {
            select(0, 2 + idx * charh, 16, 4 + idx * charh);
            tovram();
            selectanim(curr, font, idx, idx - 1);
            idx--;
        } 
        else if (act == Enter) {
            page* pnt;

            if (curr->puncts[idx]->switcher.status != NULL) 
                pnt = curr->puncts[idx].switcher;
            else if (curr->puncts[idx]->button.name != NULL)
                pnt = curr->puncts[idx].button;

            if (curr->puncts[idx]->switcher.status != NULL) {
                *curr->puncts[idx]->switcher.status ^= 1;
            } else if (curr->puncts[idx]->button.name != NULL) {
                if (curr->puncts[idx]->button.func == NULL) {
                    curr = curr->puncts[idx]->button.next;
                    idx = 0;
                    count = 0;
                    while (curr->puncts[count]) count++;
                } else {
                    curr->puncts[idx]->button.func(); // 04.09.26 Это пиздец с указателями эти ->->->
                }
            }
        }
    }
};
