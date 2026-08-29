#pragma once

#include <cstdint>

// ALL PLATFORMS
class PSR {
    uint32_t rng_state = 123456789u;
    public:
      void inline setSeed(uint32_t seed) {
        rng_state = seed;
      }

      uint32_t random() {
        uint32_t x = rng_state;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        rng_state = x;
        return x;
      }
};

#include <cstdint>

class RNGadress {
private:
    volatile uint32_t* address;

public:
    // Принимаем сырой адрес регистра (например, 0x50060800)
    explicit RNGadress(uintptr_t hwadress = 0) {
        address = reinterpret_cast<volatile uint32_t*>(hwadress);
    }

    uint32_t next() {
        return *address; 
    }
};

// class RNGanalog {
// private:
//     volatile uptr_t pin = nullptr;
// public:
    
// };