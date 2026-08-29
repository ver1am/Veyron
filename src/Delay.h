#pragma once

#include <cstdint>

#if defined(__AVR__)
    // Это я кстати спиздил у либы какойто
    void inline _delay_loop_2(uint16_t __count)
    {
        __asm__ volatile (
            "1: sbiw %0,1" "\n\t"
            "brne 1b"
            : "=w" (__count)
            : "0" (__count)
        );
    }

    static inline void delay_us(uint16_t us) {
        // На 16 МГц один цикл функции _delay_loop_2 занимает 4 такта (0.25 мкс)
        // Делим микросекунды на 0.25 (то есть умножаем на 4), чтобы получить точное время
        _delay_loop_2(us * 4);
    }
#elif defined(ESP8266)
    #include "user_interface.h"

    extern "C" void yield(void);

    static inline uint32_t get_cycles() {
        uint32_t ccount;
        __asm__ volatile("rsr %0, ccount" : "=a"(ccount));
        return ccount;
    }

    // Добавляем ICACHE_RAM_ATTR
    inline void delay_us(uint32_t us) {
        // 1. Сначала считаем целевые такты
        uint32_t ticks = us * (F_CPU / 1000000UL);
        
        // 2. И ТОЛЬКО ПОТОМ берем стартовую метку ccount
        uint32_t start = get_cycles();

        while ((get_cycles() - start) < ticks) {
            __asm__ volatile("nop");
        }
    }
#endif

static void delay_ms(uint16_t ms) {
    while (ms--) {
        delay_us(1000); // Просто крутим тысячу микросекунд в цикле
        #if defined(ESP8266)
            yield();
        #endif
    }
}