#include <cstdint>

#if defined(__AVR__)
#include <avr/io.h>
// #include <avr/interrupt.h>
#elif defined(ESP8266)
#include <uart_register.h>
#include <eagle_soc.h>
#include <ets_sys.h>
extern "C" void yield(void);
#endif

class FastSerial
{
    inline static uint8_t peeked_byte = 0; // C++17 Прикол
    inline static bool has_peeked = false;

public:
    FastSerial() = delete;

    // RX = Receive, If you want send and receive: 1 | true
    template <unsigned long baudrate, bool RX = false>
    static inline void begin()
    {
#if defined(__AVR__)
        // F_CPU Можна добавить
        constexpr uint16_t ubrr = (16000000UL / (16UL * baudrate)) - 1;

        UBRR0H = (ubrr >> 8); // Старший
        UBRR0L = ubrr;

        UCSR0B = (1 << TXEN0);
        if constexpr (RX == true)
        {
            UCSR0B |= (1 << RXEN0);
        }

        UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // Режим работы: 8 бит данных
#elif defined(ESP8266)
        // 1. GPIO1 → UART TX
        PIN_FUNC_SELECT(PERIPHS_IO_MUX_U0TXD_U, FUNC_U0TXD);

        // 2. GPIO3 → UART RX (если нужен приём)
        if constexpr (RX)
        {
            PIN_FUNC_SELECT(PERIPHS_IO_MUX_U0RXD_U, FUNC_U0RXD);
        }

        WRITE_PERI_REG(UART_CLKDIV(0), (UART_CLK_FREQ / baudrate) & UART_CLKDIV_CNT);

        // Формат данных
        constexpr uint32_t conf0 =
            (0x3 << UART_BIT_NUM_S) |      // 8 бит данных (0x3 = 8bit)
            (0x1 << UART_STOP_BIT_NUM_S) | // 1 стоп-бит
            (0x0 << 0);                    // Четность выключена
        WRITE_PERI_REG(UART_CONF0(0), conf0);

        // Очистка буфера TX и RX
        WRITE_PERI_REG(UART_CONF0(0), READ_PERI_REG(UART_CONF0(0)) | UART_TXFIFO_RST | UART_RXFIFO_RST);
        WRITE_PERI_REG(UART_CONF0(0), READ_PERI_REG(UART_CONF0(0)) & ~(UART_TXFIFO_RST | UART_RXFIFO_RST));

        // Отключаем прерывания
        WRITE_PERI_REG(UART_CONF1(0), 0);
        WRITE_PERI_REG(UART_INT_ENA(0), 0);
#endif
    }

    static inline bool available()
    {
        if (has_peeked)
            return true;

#if defined(__AVR__)
        return (UCSR0A & (1 << RXC0));
#elif defined(ESP8266)
        return READ_PERI_REG(UART_STATUS(0)) & UART_RXFIFO_CNT;
#endif
    }

    // Отправка одного символа (байта)
    static inline void write(char c)
    {
#if defined(__AVR__)
        while (!(UCSR0A & (1 << UDRE0)))
            ;
        UDR0 = c;
#elif defined(ESP8266)
        while (((READ_PERI_REG(UART_STATUS(0)) >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT) >= 126)
            ;
        WRITE_PERI_REG(UART_FIFO(0), c);
#endif
    }

    static inline uint8_t peek()
    {
        if (!has_peeked)
        {
            if (available())
            {
                peeked_byte = read();
                has_peeked = true;
            }
            else
            {
                return 0;
            }
        }
        return peeked_byte;
    }

    // read eates byte from buffer. Use peek() for check and not eat
    static inline uint8_t read()
    {
        if (has_peeked)
        {
            has_peeked = false;
            return peeked_byte;
        }

#if defined(__AVR__)
        return UDR0;
#elif defined(ESP8266)
        return READ_PERI_REG(UART_FIFO(0)) & 0xFF;
#endif
    }

    // TODO Сделать не блокирующим

    // Очищайте буфер ДО
    static void stockread(char *buffer, char len)
    {
        uint8_t i = 0;

        // доедаем leftover \r \n с прошлого раза
        while (available())
        {
            char b = read();
            if (b != '\r' && b != '\n')
            { // вдруг это уже реальный символ
                buffer[i++] = b;
                break;
            }
        }

        while (i < len - 1)
        {
            if (available())
            {
                char byte = read();
                if (byte == '\n' || byte == '\r')
                    break;
                buffer[i++] = byte;
            }
#if defined(ESP8266)
            yield();
#endif
        }
        buffer[i] = '\0';
    }

    // Отправка строки (массива символов)
    static void print(const char *str)
    {
        while (*str)
        {
            write(*str);
            str++;
        }
    }

    static void print(char *str)
    {
        print((const char *)str);
    }

    static constexpr const char *hex_chars = "0123456789ABCDEF";

    static void print_hex(const char *str)
    {
        while (*str)
        {
            uint8_t byte = (uint8_t)*str;
            write('0');
            write('x');
            write(hex_chars[byte >> 4]);   // старший полубайт
            write(hex_chars[byte & 0x0F]); // младший полубайт
            write(' ');
            str++;
        }
    }

    static void print_hex(uint8_t byte)
    {
        write('0');
        write('x');
        write(hex_chars[byte >> 4]);   // старший полубайт
        write(hex_chars[byte & 0x0F]); // младший полубайт
        write(' ');
    }

    template <typename T>
    static void print_hexs(T bytes)
    {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(&bytes);
        // Выводим от старшего адреса к младшему (Big-Endian представление байтов)
        for (int8_t i = sizeof(T) - 1; i >= 0; i--)
        {
            uint8_t byte = ptr[i];
            write('0');
            write('x');
            write(hex_chars[byte >> 4]);   // старший полубайт
            write(hex_chars[byte & 0x0F]); // младший полубайт
            write(' ');
        }
    }

    // Шаблон для вывода любых целочисленных типов
    template <typename T>
    static void print(T num)
    {
        // Если число отрицательное, выводим минус и делаем число положительным
        if (num < 0)
        {
            write('-');
            num = -num;
        }

        // Если пришел чистый 0, то цикл ниже не сработает, обрабатываем отдельно
        if (num == 0)
        {
            write('0');
            return;
        }

        char buffer[20]; // Буфер для хранения цифр (для 64-битных чисел максимум 20 знаков)
        uint8_t i = 0;

        // Разбираем число на цифры с конца
        while (num > 0)
        {
            buffer[i++] = (num % 10) + '0'; // Получаем символ цифры и кладем в буфер
            num /= 10;
        }

        // Выводим цифры из буфера в обратном порядке (теперь они будут слева направо)
        while (i > 0)
        {
            write(buffer[--i]);
        }
    }

    // Отправка строки с переносом каретки (замена println)
    template <typename T>
    static inline void println(T str)
    {
        print(str);
        write('\r');
        write('\n');
    }
};

using FS = FastSerial;