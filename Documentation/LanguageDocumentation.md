# SIDDHCESNA-III Architecture & Language Specification

## EBNF Grammar Definition

```ebnf
Program         ::= { Line }
Line            ::= [ Label ] [ Instruction | Directive ] [ Comment ] NEWLINE

Label           ::= '@' IDENTIFIER
Directive       ::= '#define' IDENTIFIER NUMBER

Instruction     ::= OpZero
                      | OpOneReg
                      | OpTwoReg
                      | OpImmediate

OpZero          ::= 'NOP' | 'HALT' | 'JMP' | 'JZ' | 'JG' | 'JS' | 'JO' | 'JVB' | 'JKR' | 'GETPC' | 'CALL' | 'RET'
OpOneReg        ::= ('NOT' | 'STR' | 'LOAD' | 'SETX' | 'SETY' | 'PLOT' | 'PUSH' | 'POP' | 'LDI') REGISTER
OpTwoReg        ::= ('ADD' | 'SUB' | 'MUL' | 'DIV' | 'AND' | 'OR' | 'XOR' | 'BSL' | 'BSR' | 'CMP' | 'MOV') REGISTER ',' REGISTER
OpImmediate     ::= ('LUI' | 'LLI') IMMEDIATE

REGISTER        ::= 'r' [0-9] | 'r' '1' [0-5] | 'ACC' | 'SP' | 'MAR' | 'JTR'
IDENTIFIER      ::= [a-zA-Z_] [a-zA-Z0-9_]*
NUMBER          ::= HEX_NUM | DEC_NUM
IMMEDIATE       ::= NUMBER | Label
HEX_NUM         ::= '0x' [0-9a-fA-F]+
DEC_NUM         ::= [0-9]+
Comment         ::= '//' [^\n]*

1. Syntax Rules

    Case Sensitivity: Mnemonics (e.g., ADD, MOV) and register names (r0-r15, ACC, SP, MAR, JTR) are case-insensitive.
    Comments: Use // for single-line comments. Example: MOV r0, r1 // Copy r1 to r0
    Labels: Defined using the @ prefix (e.g., @LOOP). Labels store the memory address of the instruction immediately following them.
    Directives: Use #define to map a name to a 16-bit RAM address or constant value. Example: #define SCREEN 0x0000. Defined constants can be used as immediates in LUI and LLI if the value fits in 8 bits.

2. Instruction Set Reference
Data Movement & Immediates

    MOV <dest>, <src> — Copies content from src register to dest register.
    LUI <value> — Loads an 8-bit value into the upper byte of a temporary immediate register.
    LLI <value> — Loads an 8-bit value into the lower byte of the temporary immediate register.
    LDI <dest> — Copies the 16-bit temporary immediate value into dest.

    LUI and LLI each accept an unsigned 8-bit value (0 through 255). They preserve the other byte in the temporary immediate register. Use LUI <upper-byte>, LLI <lower-byte>, then LDI <dest> to load a 16-bit value. For example, LUI 0x12 followed by LLI 0x34 and LDI r9 loads 0x1234 into r9. Values may be decimal, hexadecimal, or #define constants.

ALU-Based Operations

Note: All ALU results are implicitly saved to the Accumulator (r13 / ACC).

    ADD <src1>, <src2> — Adds contents of src1 and src2.
    SUB <src1>, <src2> — Subtracts src2 from src1.
    MUL <src1>, <src2> — Multiplies src1 by src2.
    DIV <src1>, <src2> — Divides src1 by src2 (stores integer quotient).
    AND <src1>, <src2> — Bitwise AND between src1 and src2.
    OR <src1>, <src2> — Bitwise OR between src1 and src2.
    XOR <src1>, <src2> — Bitwise XOR between src1 and src2.
    NOT <src> — Inverts all bits of the src register.
    BSL <src>, <amt> — Shifts bits of src left by the value in amt.
    BSR <src>, <amt> — Shifts bits of src right by the value in amt.
    CMP <src1>, <src2> — Subtracts src2 from src1 to update internal flags (result discarded).

Control Flow & Branching

Note: All jump operations implicitly look up the 16-bit destination address inside register r12 (JTR).

    JMP — Unconditionally copies address from r12 into the Program Counter (PC).
    JZ — Copies address from r12 into PC if Zero flag is active.
    JG — Copies address from r12 into PC if Greater flag is active.
    JS — Copies address from r12 into PC if Smaller/Sign flag is active.
    JO — Copies address from r12 into PC if Overflow flag is active.
    JVB — Copies address from r12 into PC if Vblank hardware signal is active.
    JKR — Copies address from r12 into PC if the Key Ready input flag is active.
    GETPC — Reads the current Program Counter value into SP.
    CALL — Pushes the return address and jumps to the target held in MAR.
    RET — Restores the saved return address back into the PC.

Memory & Stack Operations

    LOAD <dest> — Reads RAM from address stored in r15 (MAR) into dest.
    STR <src> — Writes content of src into RAM address stored in r15 (MAR).
    PUSH <src> — Writes src into the stack memory pointed at by SP.
    POP <dest> — Reads the value at the current stack pointer into dest.
    NOP — Does nothing for one clock cycle.
    HALT — Stops processor execution loops until external reset.

3. Programming Logic & Patterns

    Memory Access Pattern: Because LOAD and STR rely on r15 (MAR) as a pointer, you must first move your target address into r15 before executing memory commands.
    Jump Target Pattern: Before triggering any jump (JMP, JZ, etc.), ensure the target address is loaded into r12 (JTR).
    Accumulator Pattern: Since ALU operations target r13 (ACC) by default, ensure operands are positioned correctly in source registers prior to execution.
