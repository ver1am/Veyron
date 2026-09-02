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
    void text(STRING text,Font& font,uint8_t x,uint8_t y) {
        CursorS cur;
        cur.xCur = x;
        cur.yCur = y;
        Gfx.Display.Text(text,font,cur);
    }

    public:
    void drawpage(page* PAGE,Font& font) {
        uint8_t height = 0;
        for (uint8_t i = 0; PAGE->puncts[i] != NULL;i++) {
            text(PAGE->puncts[i]->name,font,0,height);
            height += 14;
        }
    }

    // void menu(page* Startpage,Font& font) {
        
    // }    
};