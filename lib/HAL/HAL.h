/*

    #include this HAL.h in wrappers

*/

#include <c_types.h>

// IR

class IRsendPFI;

class irsend {
private:
    
    IRsendPFI* impl;

public:
    explicit irsend(uint8 DPIN);
    ~irsend();

    void init();

    void send_NEC(uint32 code);
};

class IRrecvPFI;

struct IRdecode_t {
    uint64_t code;
    uint8_t protocol;
};

class irrecv {
private:

    IRrecvPFI* impl;

public:
    explicit irrecv(uint8 DPIN);
    ~irrecv();

    void enableIRIn();

    void disableIRIn();

    void resume();

    bool decode(IRdecode_t* decode);
};