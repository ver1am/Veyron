#include "../HAL.h"

class PFI;

class IR {
private:
    
    PFI* impl;

public:
    explicit IR(uint8 DPIN);
    ~IR();

    void init();

    void send_NEC(uint16 address, uint16 command);
};