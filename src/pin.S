.literal_position
.text
.global asm_pin

# a2 = DPIN
# a3 = 0/1
asm_pin:
    movi a8, 0x60000304

    ssl a2
    sll a3,a3

    s32i a3,a8,0
    ret