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
                      | OpRegImm

OpZero          ::= 'NOP' | 'HALT' | 'JMP' | 'JZ' | 'JG' | 'JS' | 'JO' | 'JVB' | 'JKR' | 'GETPC' | 'CALL' | 'RET'
OpOneReg        ::= ('NOT' | 'STR' | 'LOAD' | 'SETX' | 'SETY' | 'PLOT' | 'PUSH' | 'POP') REGISTER
OpTwoReg        ::= ('ADD' | 'SUB' | 'MUL' | 'DIV' | 'AND' | 'OR' | 'XOR' | 'BSL' | 'BSR' | 'CMP' | 'MOV') REGISTER ',' REGISTER
OpRegImm        ::= ('LUI' | 'LLI' | 'LRI') REGISTER ',' IMMEDIATE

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
    Labels: Defined using the @ prefix (e.g., @LOOP). Labels store the memory address of the instruction immediately following them. Use a label as an immediate with its @ prefix, such as LUI r0, @LOOP.
    Directives: Use #define to map a name to a 16-bit RAM address or constant value. Example: #define SCREEN 0x0000. Defined constants can be used as immediates in LUI, LLI, and LRI, for example: #define VALUE 356 followed by LUI r0, VALUE.

2. Instruction Set Reference
Data Movement & Immediates

    MOV <dest>, <src> — Copies content from src register to dest register.
    LUI <dest>, <value> — Loads bits [13:7] of a 16-bit value into the middle bits of dest.
    LLI <dest>, <value> — Loads bits [6:0] of a 16-bit value into the lower bits of dest (preserves upper bits).
    LRI <dest>, <value> — Loads bits [15:14] of a 16-bit value into the top bits of dest.

    Each immediate instruction accepts the same full 16-bit value (0 through 65535) and selects its own bit range. For example, LUI r0, 8 encodes 0 in the upper slots, while LLI r0, 8 encodes 8 in the lower slots. Use LUI, LLI, and LRI with the same value to load all 16 bits. Values can be decimal, hexadecimal, #define constants, or @label addresses.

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
