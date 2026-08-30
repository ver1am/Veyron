#pragma once

#include "Delay.h"

#if defined(__AVR__)
    #include <avr/io.h>
#elif defined(ESP8266)
    #include <eagle_soc.h>
    #include <gpio.h>
    #include <os_type.h>
#endif

#if defined(__AVR__)

// * DDRB - 8-13
// * DDRC - A0-A5
// * DDRD - 0-7

// TODO: Аналоговые пины

template <uint8_t PIN>
class Pin {
    private:
        static constexpr bool ISPORTD = (PIN <= 7);
        static constexpr uint8_t BIT = ISPORTD ? PIN : (PIN - 8);

    public:
        class Settings {
            public:
                static inline void IN() {
                    if constexpr (ISPORTD) {
                        DDRD |= (0 << BIT);
                    } else {
                        DDRB |= (0 << BIT);
                    }
                }

                static inline void OUT() {
                    if constexpr (ISPORTD) {
                        DDRD |= (1 << BIT);
                    } else {
                        DDRB |= (1 << BIT);
                    }  
                }

                static inline void PULLUP() {
                    if constexpr (ISPORTD) {
                        PORTD |= (1 << BIT);
                    } else {
                        PORTB |= (1 << BIT);
                    }
                }
        };

        static inline bool GetStatus() {
            if constexpr (ISPORTD) {
                return PIND & (1 << BIT);
            } else {
                return PINB & (1 << BIT);
            }
        }

        static void SetStatus(bool TF) {
            if constexpr (ISPORTD) {
                if (TF) {
                    PORTD |= (1 << BIT);
                } else {
                    PORTD &= ~(1 << BIT);
                }
            } else {
                if (TF) {
                    PORTB |= (1 << BIT);
                } else {
                    PORTB &= ~(1 << BIT);
                }
            }
        }

        // Status это какое состояние считать
        // time это в микросекундах типо 1/1000 милисекунды 1/1000 секунды
        // TODO Переделать потому что это пиздец
        static long pulsein(bool Status, long timeout) {
            long timeoutmax = timeout;
            if constexpr (ISPORTD) {
                long pulsetime = 0;
                while(((PIND & (1 << BIT)) != 0) != Status) {
                    if (--timeout <= 0) return 0;
                    delay_us(1);
                }
                timeout = timeoutmax;
                while(((PIND & (1 << BIT)) != 0) == Status) {
                    if (--timeout <= 0) return 0;
                    delay_us(1);
                    pulsetime++;
                }
                return pulsetime * 4;
            } else {
                long pulsetime = 0;
                while(((PINB & (1 << BIT)) != 0) != Status) {
                    if (--timeout <= 0) return 0;
                    delay_us(1);
                }

                timeout = timeoutmax;
                while(((PINB & (1 << BIT)) != 0) == Status) {
                    if (--timeout <= 0) return 0;
                    delay_us(1);
                    pulsetime++;
                }
                return pulsetime * 4;
            }
        }
};
#elif defined(ESP8266)
    static const uint8_t D0   = 16;
    static const uint8_t D1   = 5;
    static const uint8_t D2   = 4;
    static const uint8_t D3   = 0;
    static const uint8_t D4   = 2;
    static const uint8_t D5   = 14;
    static const uint8_t D6   = 12;
    static const uint8_t D7   = 13;
    static const uint8_t D8   = 15;
    static const uint8_t D9   = 3;
    static const uint8_t D10  = 1;

    static const uint8_t BUILTIN_LED = 2; // 0 Its light

    enum direction : uint8_t {
        INPUT,
        OUTPUT,
        INPUT_PULLUP
    };

    // USE MACROSES D0-D10
    class Pin {
        static constexpr uint32_t GPIO_MUX_REG[16] = {
            PERIPHS_IO_MUX_GPIO0_U,  // GPIO0
            PERIPHS_IO_MUX_U0TXD_U,  // GPIO1
            PERIPHS_IO_MUX_GPIO2_U,  // GPIO2
            PERIPHS_IO_MUX_U0RXD_U,  // GPIO3
            PERIPHS_IO_MUX_GPIO4_U,  // GPIO4
            PERIPHS_IO_MUX_GPIO5_U,  // GPIO5
            0, 0, 0,                 // GPIO6, 7, 8 (заняты flash-памятью)
            PERIPHS_IO_MUX_SD_DATA2_U, // GPIO9
            PERIPHS_IO_MUX_SD_DATA3_U, // GPIO10
            0,                       // GPIO11 (занят flash-памятью)
            PERIPHS_IO_MUX_MTDI_U,   // GPIO12
            PERIPHS_IO_MUX_MTCK_U,   // GPIO13
            PERIPHS_IO_MUX_MTMS_U,   // GPIO14
            PERIPHS_IO_MUX_MTDO_U    // GPIO15
        };

        static constexpr uint8_t GPIO_FUNC[16] = {
            FUNC_GPIO0, FUNC_GPIO1, FUNC_GPIO2, FUNC_GPIO3,
            FUNC_GPIO4, FUNC_GPIO5, 0, 0, 0,
            FUNC_GPIO9, FUNC_GPIO10, 0,
            FUNC_GPIO12, FUNC_GPIO13, FUNC_GPIO14, FUNC_GPIO15
        };
        
        public:

            static inline void output(uint32_t mask) {
                GPIO_REG_WRITE(GPIO_ENABLE_W1TS_ADDRESS, mask);
            }

            static inline void input(uint32_t mask) {
                GPIO_REG_WRITE(GPIO_ENABLE_W1TC_ADDRESS, mask);
            }
        
            /// @brief 
            /// @param dir OUTPUT or INPUT or INPUT_PULLUP
            static inline void direction(uint8_t DPIN,direction dir) {
                if (dir == OUTPUT) {
                    uint32_t pin_addr = PERIPHS_GPIO_BASEADDR + GPIO_PIN_ADDR(DPIN);
                    
                    CLEAR_PERI_REG_MASK(pin_addr, GPIO_PIN_SOURCE_MASK | GPIO_PIN_PAD_DRIVER_MASK);
                    GPIO_REG_WRITE(GPIO_ENABLE_W1TS_ADDRESS, (1 << DPIN));
                } else if (dir == INPUT) {
                    GPIO_REG_WRITE(GPIO_ENABLE_W1TC_ADDRESS, (1 << DPIN));
                    CLEAR_PERI_REG_MASK(GPIO_MUX_REG[DPIN], PERIPHS_IO_MUX_PULLUP);
                } else if (dir == INPUT_PULLUP) {
                    GPIO_REG_WRITE(GPIO_ENABLE_W1TC_ADDRESS, (1 << DPIN));
                    SET_PERI_REG_MASK(GPIO_MUX_REG[DPIN], PERIPHS_IO_MUX_PULLUP);
                }
            }

            static inline void func(uint8_t DPIN) {
                PIN_FUNC_SELECT(GPIO_MUX_REG[DPIN], GPIO_FUNC[DPIN]);
            }

            static inline bool read(uint8_t DPIN) {
                return (GPIO_REG_READ(GPIO_IN_ADDRESS) >> DPIN) & 1;
            }

            // For debug
            static inline bool readOutput(uint8_t DPIN) {
                return (GPIO_REG_READ(GPIO_OUT_ADDRESS) >> DPIN) & 1;
            }

            static inline void write(uint8_t DPIN,uint8_t value) {
                if (value)
                    GPIO_REG_WRITE(GPIO_OUT_W1TS_ADDRESS, (1 << DPIN));
                else
                    GPIO_REG_WRITE(GPIO_OUT_W1TC_ADDRESS, (1 << DPIN));
            }

            static inline uint16_t adc() {
                return system_adc_read();
            }
    };
#endif