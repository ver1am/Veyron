#include "HAL.h"

#if defined(ESP8266)
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRrecv.h>

class IRsendPFI {
public:
    IRsend sender;

    explicit IRsendPFI(uint8_t DPIN) : sender(DPIN) {};
};

irsend::irsend(uint8_t DPIN) {
    impl = new IRsendPFI(DPIN);
};

irsend::~irsend() {
    delete impl;
}

void irsend::init() {
    impl->sender.begin();
}
void irsend::send_NEC(uint32 code) {
    impl->sender.sendNEC(code);
}

class IRrecvPFI {
public:
    IRrecv recv;
    
    explicit IRrecvPFI(uint8_t DPIN) : recv(DPIN) {};
};

irrecv::irrecv(uint8_t DPIN) {
    impl = new IRrecvPFI(DPIN);
};

irrecv::~irrecv() {
    delete impl;
}

void irrecv::enableIRIn() {
    impl->recv.enableIRIn();
}

void irrecv::disableIRIn() {
    impl->recv.disableIRIn();
}

void irrecv::resume() {
    impl->recv.resume();
}

bool irrecv::decode(IRdecode_t* decode) {
    decode_results code;
    if (impl->recv.decode(&code)) {
        decode->code = code.value;
        decode->protocol = code.decode_type;
        return true;
    }
    return false;
}

#endif