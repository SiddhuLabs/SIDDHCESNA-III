// Fill the 256 x 192 display with white pixels.

// r0 = X coordinate
// r1 = Y coordinate
// r2 = screen width  (256)
// r3 = screen height (192)
// r4 = increment     (1)
// r5 = white         (1)

LUI 0x00
LLI 0
LDI r0

LUI 0x00
LLI 0
LDI r1

LUI 0x01
LLI 0
LDI r2

LUI 0x00
LLI 192
LDI r3

LUI 0x00
LLI 1
LDI r4

MOV r5, r4

@next_row
SETY r1

@next_pixel
SETX r0
PLOT r5

// Increment X.
ADD r0, r4
MOV r0, r13

// Continue across the row while X < 256.
CMP r0, r2
LUI 0x00
LLI @next_pixel
LDI r12
JS

@after_row
// Reset X and increment Y.
LUI 0x00
LLI 0
LDI r0

ADD r1, r4
MOV r1, r13

// Continue to the next row while Y < 192.
CMP r1, r3
LUI 0x00
LLI @next_row
LDI r12
JS
LUI 0x00
LLI @done
LDI r12
JMP

@done
HALT
