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

    static inline uint32_t interrupts_disable(void) {
        uint32_t old_ps;
        __asm__ volatile("rsil %0, 15" : "=a"(old_ps));
        return old_ps;
    }

    static inline void interrupts_restore(uint32_t old_ps) {
        __asm__ volatile("wsr %0, ps; isync" :: "a"(old_ps));
    }

    inline void delay_us(uint32_t us) {
        uint32_t ticks = us * (F_CPU / 1000000UL);

        uint32_t saved_ps = interrupts_disable(); 
        uint32_t start = get_cycles();

        while ((get_cycles() - start) < ticks) {
            __asm__ volatile("nop");
        }

        interrupts_restore(saved_ps); 
    }
#endif

// interupts disabled on delay
static void delay_ms(uint16_t ms) {
    while (ms--) {
        delay_us(1000);
        #if defined(ESP8266)
            yield();
        #endif
    }
}