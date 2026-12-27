# SIDDHCESNA-III Instruction Set Architecture (ISA) Specification

This document provides the authoritative architectural constraints, register map, memory configuration, and instruction encoding details for the 16-bit SIDDHCESNA-III processor framework.

---

## Architectural Reference

-   **Word Size:** 16-bit
-   **Instruction Format:** `[5-bit opcode][11-bit Parameters]`
-   **RAM Size:** 64 KB
-   **Flags:** Zero, Greater, Smaller, Overflow, Carry, Vblank, KeyReady
-   **Register:** R0 - R11 (General Purpose Reg), R12 - R15 (Specialised Reg)

---

## Register Map (16 Total)

All registers are 16 bits wide. 

| Register Identifier | Binary ID | Description / Role |
| :--- | :--- | :--- |
| `r0` – `r11` | `0000` – `1011` | General Purpose Registers (GPR) |
| `r12` / `jtr` | `1100` | **Jump Target Register** (Holds target addresses for all JMP/Branching ops) |
| `r13` / `acc` | `1101` | **Accumulator** (Default destination for all ALU operations) |
| `r14` / `sp` | `1110` | **Stack Pointer** |
| `r15` / `mar` | `1111` | **Memory Address Register** (Holds addresses for `LOAD`/`STR`) |

The temporary immediate register used by `LUI` and `LLI` is internal and is not addressable as one of these 16 registers.

## FLAGS

Flags hold the results of ALU operations or the current state of hardware inputs.
Conditional branch instructions read their corresponding flag and jump to the
address in `r12` (`JTR`) when it is set.

| Flag | Set when |
| :--- | :--- |
| **Zero (Z)** | An ALU result is zero; `CMP` sets it when its operands are equal. |
| **Greater (G)** | `CMP` finds `src1 > src2`. |
| **Smaller (S)** | `SUB` produces a negative result, or `CMP` finds `src1 < src2`. |
| **Overflow (V)** | `ADD` or `MUL` exceeds the 16-bit unsigned range, or `DIV` uses a zero divisor. |
| **Carry (C)** | An addition produces a carry out of bit 15. |
| **Vblank (VB)** | The display is in its vertical blanking interval. |
| **KeyReady (KR)** | A keyboard input is available to the processor. |

ALU instructions refresh the ALU flags on each operation. `CMP` updates `Z`,
`G`, and `S` and discards its result. `JZ`, `JG`, `JS`, `JO`, `JVB`, and `JKR`
test `Z`, `G`, `S`, `V`, `VB`, and `KR`, respectively.

---

## 📺 Display & Clock Configuration

-   **Display Resolution:** 256 × 192 = 49,152 pixels
-   **Refresh Rate:** 60 Hz
-   **Raw Display Bandwidth:** 49,152 × 60 = 2,949,120 Hz (~2.95 MHz)
-   **System Clock Speed:** 4.0 MHz
-   *Note: Approximately 1.05 million spare cycles per frame are available for core processing and execution logic.*

---

## 🛠️ Instruction Matrix & Encodings

### 1. System Operations

#### `NOP` (No Operation) — Opcode 0 (`00000`)
-   **Description:** Do nothing for one clock cycle.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `00000 00000000000`

#### `HALT` (Halt Execution) — Opcode 27 (`11011`)
-   **Description:** Stops processor execution loops until an external hardware reset occurs.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `11011 00000000000`

---

### 2. ALU-Based Operations
*All arithmetic and logic operations implicitly write back their results to the Accumulator (`r13`/`acc`) unless stated otherwise.*

#### `ADD` (Addition) — Opcode 1 (`00001`)
-   **Description:** Adds contents of `src1` and `src2`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00001 ssss aaaa 000`

#### `SUB` (Subtraction) — Opcode 2 (`00010`)
-   **Description:** Subtracts `src2` from `src1`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00010 ssss aaaa 000`

#### `MUL` (Multiplication) — Opcode 3 (`00011`)
-   **Description:** Multiplies `src1` by `src2`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00011 ssss aaaa 000`

#### `DIV` (Division) — Opcode 4 (`00100`)
-   **Description:** Divides `src1` by `src2` and stores the integer quotient.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00100 ssss aaaa 000`

#### `AND` (Bitwise AND) — Opcode 5 (`00101`)
-   **Description:** Performs a bitwise AND between `src1` and `src2`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00101 ssss aaaa 000`

#### `OR` (Bitwise OR) — Opcode 6 (`00110`)
-   **Description:** Performs a bitwise OR between `src1` and `src2`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00110 ssss aaaa 000`

#### `XOR` (Bitwise XOR) — Opcode 7 (`00111`)
-   **Description:** Performs a bitwise XOR between `src1` and `src2`.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `00111 ssss aaaa 000`

#### `NOT` (Bitwise NOT) — Opcode 8 (`01000`)
-   **Description:** Inverts all bits of the `src` register.
-   **Format:** `[5-bit Opcode][4-bit src][7-bit Unused]`
-   **Binary Layout:** `01000 ssss 0000000`

#### `BSL` (Bitshift Left) — Opcode 9 (`01001`)
-   **Description:** Shifts bits of `src` left by the numeric value inside the `amt` register.
-   **Format:** `[5-bit Opcode][4-bit src][4-bit amt][3-bit Unused]`
-   **Binary Layout:** `01001 ssss aaaa 000`

#### `BSR` (Bitshift Right) — Opcode 10 (`01010`)
-   **Description:** Shifts bits of `src` right by the numeric value inside the `amt` register.
-   **Format:** `[5-bit Opcode][4-bit src][4-bit amt][3-bit Unused]`
-   **Binary Layout:** `01010 ssss aaaa 000`

#### `CMP` (Compare) — Opcode 11 (`01011`)
-   **Description:** Compares `src1` and `src2` to update the Zero, Greater, and Smaller flags. The actual calculation result is discarded.
-   **Format:** `[5-bit Opcode][4-bit src1][4-bit src2][3-bit Unused]`
-   **Binary Layout:** `01011 ssss aaaa 000`

---

### 3. Immediate & Data Movement
`LUI` and `LLI` build a 16-bit value in the processor's temporary immediate register. `LDI` copies that value into a general or special-purpose register.

#### `LUI` (Load Upper Immediate) — Opcode 12 (`01100`)
-   **Description:** Loads an 8-bit immediate into bits `[15:8]` of the temporary immediate register, preserving its lower byte.
-   **Format:** `[5-bit Opcode][8-bit Immediate][3-bit Unused]`
-   **Binary Layout:** `01100 iiiiiiii 000`

#### `LLI` (Load Lower Immediate) — Opcode 13 (`01101`)
-   **Description:** Loads an 8-bit immediate into bits `[7:0]` of the temporary immediate register, preserving its upper byte.
-   **Format:** `[5-bit Opcode][8-bit Immediate][3-bit Unused]`
-   **Binary Layout:** `01101 iiiiiiii 000`

#### `LDI` (Load Immediate) — Opcode 14 (`01110`)
-   **Description:** Copies the complete 16-bit value from the temporary immediate register into `dest`.
-   **Format:** `[5-bit Opcode][4-bit dest][7-bit Unused]`
-   **Binary Layout:** `01110 dddd 0000000`
-   **Syntax:** `LDI r9`

Use `LUI <upper-byte>` followed by `LLI <lower-byte>` to assemble a value, then `LDI <dest>` to copy it. Each numeric immediate is an unsigned 8-bit value (`0`–`255`), supplied as a literal or a constant. For example, `LUI 0x12` followed by `LLI 0x34` and `LDI r9` loads `0x1234` into `r9`.

When an immediate is a code label, `LUI @label` loads its upper byte and
`LLI @label` loads its lower byte. This supports 16-bit code addresses, for
example `LUI @loop`, `LLI @loop`, and `LDI r12` before a conditional branch.

#### `MOV` (Move Data) — Opcode 22 (`10110`)
-   **Description:** Copies data contents directly from the `src` register into the `dest` register.
-   **Format:** `[5-bit Opcode][4-bit dest][4-bit src][3-bit Unused]`
-   **Binary Layout:** `10110 dddd ssss 000`

---

### 4. Control Flow & Branching
*All jumping and branch execution sequences implicitly look up their 16-bit address constraints inside target tracking register `r12` (`jtr`).*

#### `JMP` (Unconditional Jump) — Opcode 28 (`11100`)
-   **Description:** Unconditionally copies the target memory address from `r12` into the Program Counter (`PC`).
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `11100 00000000000`

#### `JZ` (Jump if Zero) — Opcode 15 (`01111`)
-   **Description:** Jumps to the address stored in `r12` if the internal **Zero** flag is set active.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `01111 00000000000`

#### `JG` (Jump if Greater) — Opcode 16 (`10000`)
-   **Description:** Jumps to the address stored in `r12` if the internal **Greater** flag is set active.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `10000 00000000000`

#### `JS` (Jump if Sign / Smaller) — Opcode 17 (`10001`)
-   **Description:** Jumps to the address stored in `r12` if the internal **Smaller (Sign)** flag is set active.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `10001 00000000000`

#### `JO` (Jump if Overflow) — Opcode 18 (`10010`)
-   **Description:** Jumps to the address stored in `r12` if the internal **Overflow** flag is set active.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `10010 00000000000`

#### `JVB` (Jump if Vblank) — Opcode 19 (`10011`)
-   **Description:** Jumps to the address stored in `r12` if the hardware and activates only at every 66660th to 66667th clock cycle
-   **Vertical Blanking** signal line is actively pulsing.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `10011 00000000000`

#### `JKR` (Jump if Key Ready) — Opcode 23 (`10111`)
-   **Description:** Jumps to the address stored in `r12` if the **Key Ready** hardware input flag is active.
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `10111 00000000000`

---

### 5. Memory & Stack Operations

#### `STR` (Store to Memory) — Opcode 20 (`10100`)
-   **Description:** Writes content of the `src` register into the RAM target specified by `r15` (`MAR`).
-   **Format:** `[5-bit Opcode][4-bit src][7-bit Unused]`
-   **Binary Layout:** `10100 ssss 0000000`

#### `LOAD` (Load from Memory) — Opcode 21 (`10101`)
-   **Description:** Reads a RAM data word from the memory address specified by `r15` (`MAR`) into the `dest` register.
-   **Format:** `[5-bit Opcode][4-bit dest][7-bit Unused]`
-   **Binary Layout:** `10101 dddd 0000000`

#### `GETPC` (Get Program Counter) — Opcode 31 (`11111`)
-   **Description:** Reads the active Program Counter tracking line value and writes it directly to `r14` (`sp`). 
-   **Format:** `[5-bit Opcode][11-bit Unused]`
-   **Binary Layout:** `11111 00000000000`

---

### 6. Native Hardware Graphics Instructions

#### `SETX` (Set Draw X Coordinate) — Opcode 25 (`11001`)
-   **Description:** Copies value from GPR directly into the hardware internal `DRAW_X` register (0–255).
-   **Format:** `[5-bit Opcode][4-bit reg_id][7-bit Unused]`
-   **Binary Layout:** `11001 dddd 0000000`

#### `SETY` (Set Draw Y Coordinate) — Opcode 26 (`11010`)
-   **Description:** Copies value from GPR directly into the hardware internal `DRAW_Y` register (0–191).
-   **Format:** `[5-bit Opcode][4-bit reg_id][7-bit Unused]`
-   **Binary Layout:** `11010 dddd 0000000`

#### `PLOT` (Draw Pixel) — Opcode 29 (`11101`)
-   **Description:** Draws a pixel at the current internal `(X, Y)` coordinates using the color value in the specified register (`0x00` = black, `0xFF` = white; any nonzero value is drawn white).
-   **Format:** `[5-bit Opcode][4-bit reg_id][7-bit Unused]`
-   **Binary Layout:** `11101 dddd 0000000`
