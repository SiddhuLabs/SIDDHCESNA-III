#define val 100
#define incrementer 1

LLI val
LDI r0

LLI incrementer
LDI r1

LLI @loop
LDI MAR

@loop   
    ADD r0, r1
    JMP // jumps to mar
    LLI @loop
    LDI r0
    // hihi infinite loop 
    JMP @loop
HALT
