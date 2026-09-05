#include "../IR.h"

#if defined(ESP8266)
#include <IRremoteESP8266.h>
#include <IRsend.h>

class PFI {
public:
    IRsend sender;

    explicit PFI(uint8_t DPIN) : sender(DPIN) {};
};

IR::IR(uint8_t DPIN) {
    impl = new PFI(DPIN);
};

IR::~IR() {
    delete impl;
}

void IR::init() {
    impl->sender.begin();
}
void IR::send_NEC(uint16 address, uint16 command) {
    impl->sender.sendNEC(impl->sender.encodeNEC(address,command));
}

#endif