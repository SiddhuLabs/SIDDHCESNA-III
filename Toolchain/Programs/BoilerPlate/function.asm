#define incrementer 0x0001
#define stack_memory 0x0C01
#define val 0x0056

// Initialize r0 with the starting value.
LUI 0x00
LLI val
LDI r0

// r1 holds the increment amount.
LUI 0x00
LLI incrementer
LDI r1

// Increment the value in r0.
ADD r0, r1

// Store the result into memory at the stack-address defined above.
LUI 0x0C
LLI 0x01
LDI MAR
STR r0



HALT
