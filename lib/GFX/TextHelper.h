#pragma once

#include "math.h"

#define STATICEXPR static constexpr

#define STRING const char*

static constexpr const char *hex_chars = "0123456789ABCDEF";

//SFINAE

// template <bool B,typename T = void>
// struct enable_if {};

// template <typename T>
// struct enable_if<true,T> {using type = T;};

// template <bool B,typename T = void>
// using enable_if_t = typename enable_if<B,T>::type;

//

template <typename T>
struct is_pointer {
    static constexpr bool value = false;
};

template <typename U>
struct is_pointer<U*> {
    static constexpr bool value = true;
};

template <typename T>
inline constexpr bool is_pointer_v = is_pointer<T>::value;

namespace std {
    template <typename T,typename Y>
    void inline fillm(T* data,Y length,T value = 0xFF) {while(length--) data[length]=value;}
}

template <typename T = uint8_t>
struct arr {
    T* data;
    uint8_t len;
};

using ARRAY8U = arr<>;
using ARRAY8 = arr<char>;

class TxT {
    public:

        static inline char* totxt(uint8_t& byte) {
            static char text[2];
            text[0] = byte;
            text[1] = '\0';
            return text;
        }

        static inline uint8_t tonum(char* str) {
            uint8_t result = 0;
            while (*str >= '0' && *str <= '9') {
                result = result * 10 + (*str - '0');
                str++;
            }
            return result;
        }

        // static inline char up(uint8_t& byte) {
        //     if (byte == '')
        //     return text;
        // }
        
        // static inline bool checktexts(const char* text0 , const char* text1) {
        //     uint8_t ltrs = sizeof(text1);
        //     for (uint8_t letter = 0; ltrs > letter ;letter++) {
        //         if (text0[letter] != text1[letter]) return false;
        //     }
        //     return true;
        // } 

        // Макс токенов не обезательно менять
        template <uint8_t tokensmax = 5>
        static inline char** lexer(char* text) {
            static char* tokens[tokensmax] = {};
            std::fillm<char*,char>(tokens,tokensmax,0x00);

            uint8_t numtoken = 0;
            uint8_t lasti = 0;
            
            // Я это делаю щас в 0:32 23.08.2026 PS. 1:02 Заработало полностью
            for (uint8_t i = 0;numtoken < tokensmax;) { 
                if (text[i] == ' ' || text[i] == '\0') {
                    tokens[numtoken++] = &text[lasti];

                    if (text[i] == '\0') break;

                    text[i] = '\0';

                    lasti = i+1;
                }
                i++;
            }

            return tokens;
        }
};