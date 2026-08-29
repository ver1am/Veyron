#pragma once

#include <cstdint>
#include <ets_sys.h>
#include <esp8266_peri.h>

// #define xt_rsil(level) (__extension__({uint32_t state; __asm__ __volatile__("rsil %0," __STRINGIFY(level) : "=a" (state) :: "memory"); state;}))
// #define xt_wsr_ps(state)  __asm__ __volatile__("wsr %0,ps; isync" :: "a" (state) : "memory")

#define ISRFUN __attribute__((section("\".iram.text." __FILE__ "." __ICACHE_STRINGIZE(__LINE__) "." __ICACHE_STRINGIZE(__COUNTER__) "\"")))

enum ETS {
    TIMER1 = 9, // T1I бит сброса. В 0
    UART   = 5, // UART_INT_CLR бит сброса. В 1
    GPIO   = 4  // GPIEC = (1 << pin)
};

// 24.08.2026 Делаю
class intr {
    static void ISRFUN isrfun(void* para, void* frame) {
        // Указатель на ISR равняется para который тоже указатель на ISR
        ISR* isr = (ISR*)para;

        isr->func();

        // Сброс прерывания бита
        *isr->intrbit = isr->clr_v;
    }

    public:

    struct ISR {
        volatile uint32_t* intrbit;
        uint32_t clr_v;
        void (*func)();
    };

    static ISR otpravka[16];

    struct TimerCfg {
        uint8_t div      : 2; // Div1 - 0 . Div16 - 1 . Div 256 - 1 .
        uint8_t inttype  : 1; // 0 Edge 1 Level
        uint8_t loop     : 1; // Reload - 1
        uint8_t padding  : 4; // Padding
        uint32_t set;         // Set start
    };


    /*  
        intb
        RXFIFO_FULL_INT_ENA   (1 << 0)   // FIFO заполнен до порога
        TXFIFO_EMPTY_INT_ENA  (1 << 1)   // FIFO опустел
        PARITY_ERR_INT_ENA    (1 << 2)   // ошибка чётности
        FRM_ERR_INT_ENA       (1 << 3)   // ошибка фрейма
        RXFIFO_OVF_INT_ENA    (1 << 4)   // переполнение FIFO
        DSR_CHG_INT_ENA       (1 << 5)   // изменение DSR
        CTS_CHG_INT_ENA       (1 << 6)   // изменение CTS
        BRK_DET_INT_ENA       (1 << 7)   // обнаружен break
        RXFIFO_TOUT_INT_ENA   (1 << 8)   // таймаут чтения  
        
        conf
        Биты 0-6:   RXFIFO_FULL_THRHD    — порог FIFO (1-127 байт)
        Биты 7-13:  TXFIFO_EMPTY_THRHD   — порог пустоты FIFO
        Биты 24-30: RX_TOUT_THRHD        — таймаут чтения (в символах)
        Бит 31:     RX_TOUT_EN           - включение таймаута
        ex. UART_RX_TOUT_EN | (UART_RX_TOUT_THRHD << 24)
    */

    struct UARTCfg {
        uint32_t intb;
        uint32_t conf;
    };

    struct GPIOCfg {
        uint8_t pin : 4; // GPIO 0-15
        uint8_t mode: 3; // 0:disable,1:rising,2:falling,3:change,4:low,5:high
        uint8_t padding : 1;
    };

    struct Settings {
        union {
            TimerCfg timer;
            UARTCfg uart;
            GPIOCfg gpio;
        };
    };

    static void setattach(ETS type, void (*func)(),Settings s) {
        // 25.08.2026 Я обьеденил две функии в одну эту
        otpravka[type].func = func;
        switch (type) {
            case ETS::TIMER1:
                otpravka[type].intrbit = &T1I;
                otpravka[type].clr_v   = 0;

                // Настройка таймера: enable=1, DIV16=1, int_type=0 (edge), reload=1 (auto)
                T1C = (1 << TCTE) | ((s.timer.div & 3) << TCPD) | ((s.timer.inttype & 1) << TCIT) | ((s.timer.loop & 1) << TCAR);
                T1L = s.timer.set & 0x7FFFFF;   // 1 сек @ 5 МГц
                if (!s.timer.inttype) TEIE |= TEIE1;
                break;
            case ETS::UART:
                otpravka[type].intrbit = &U0IC;
                otpravka[type].clr_v   = 0x1FF;

                U0C1 |= s.uart.conf;
                U0IE |= s.uart.intb;
                break;
            case ETS::GPIO:
                otpravka[type].intrbit = &GPIEC;
                otpravka[type].clr_v = (1 << s.gpio.pin);

                ets_isr_mask((1<<type));
                GPC(s.gpio.pin)         &= ~(0xF << GPCI);
                GPC(s.gpio.pin)         |= (s.gpio.mode << GPCI);
                break;
            default:
                return;
        }

        *otpravka[type].intrbit = otpravka[type].clr_v;

        ets_isr_attach(type,isrfun,&otpravka[type]);
        ets_isr_unmask((1<<type));
    }
};