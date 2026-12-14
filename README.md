# SIDDHCESNA-III Custom 16-Bit Processor Architecture

An emulator and toolchain implementation for the **SIDDHCESNA-III**, a high-performance, keyboard-driven custom 16-bit single-cycled computer architecture optimized for retro game processing and embedded simulation loops.

---

## Hardware Constraints Specification

- **Word Size:** 16-bit native registers and data paths.
- **Instruction Format:** Fixed-width `[5-bit opcode][11-bit Parameters]`.
- **RAM Size:** 64 KB total addressable byte space.
- **System Clock:** 4.0 MHz.
- **Display Output:** 256 × 192 resolution running at a crisp 60 Hz frame rate.
- **Raw Bandwidth:** ~2.95 MHz.
- **Overhead headroom:** ~1.05 million spare processing clock cycles available per frame for active software logic.

### Status Flags
- **Zero (Z):** Triggered if an ALU operation equals 0.
- **Greater (G):** Triggered if `src1 > src2` during a comparison.
- **Smaller (S):** Triggered if a calculation drops below 0 or `src1 < src2`.
- **Overflow (V):** Triggered when `ADD` or `MUL` exceeds 16 bits, or `DIV` uses a zero divisor.
- **Carry (C):** Triggered when `ADD` carries out of bit 15.
- **Vblank (VB):** Hardware vertical blanking signaling window for safe video updates.
- **KeyReady (KR):** Hardware keyboard input is available.

---

## Register Configuration Mapping (16 Total)

| Register | Name | Architectural Function Reference |
| :--- | :--- | :--- |
| `r0` – `r11` | **GPR** | General Purpose Registers for application data handling. |
| `r12` | **JTR** | Jump Target Register. Holds destination addresses for branching. |
| `r13` | **ACC** | Accumulator. Default target location for ALU operations. |
| `r14` | **SP** | Stack Pointer. Points to the current top of the system stack. |
| `r15` | **MAR** | Memory Address Register. Holds addresses for RAM load/store cycles. |

---

## 🧠 Memory Allocation Blueprint

```text
+-------------------+ 0xFFFF  (Keyboard Input MMIO)
|   Fixed I/O Port  |
+-------------------+
|   Runtime Storage  | 60 KB transient execution area
+-------------------+ 0x1000
|   Stack Memory    | 4 KB Dedicated Stack Space
+-------------------+ 0x0000
```

---

## 🛠️ Complete Instruction Set Architecture (ISA)

### 1. System Operations
- **`0: NOP`** | `[00000][00000000000]` | Idle the execution core for 1 cycle.
- **`27: HALT`** | `[11011][00000000000]` | Freezes execution state until physical manual reset.

### 2. Arithmetic & Logic Unit (ALU)
*All operations default their calculation destinations into `r13` (ACC) unless noted otherwise.*
- **`1: ADD`** | `[00001][src1_4b][src2_4b][000]` | Adds `src1` to `src2`. Sets Zero/Overflow.
- **`2: SUB`** | `[00010][src1_4b][src2_4b][000]` | Subtracts `src2` from `src1`. Sets Zero/Smaller.
- **`3: MUL`** | `[00011][src1_4b][src2_4b][000]` | Multiplies `src1` by `src2`. Sets Zero/Overflow.
- **`4: DIV`** | `[00100][src1_4b][src2_4b][000]` | Integer division of `src1 / src2`. Protection fallback to `0xFFFF` on divide-by-zero.
- **`5: AND`** | `[00101][src1_4b][src2_4b][000]` | Bitwise AND.
- **`6: OR`** | `[00110][src1_4b][src2_4b][000]` | Bitwise OR.
- **`7: XOR`** | `[00111][src1_4b][src2_4b][000]` | Bitwise XOR.
- **`8: NOT`** | `[01000][src_4b][0000000]` | Bitwise NOT inversion of input source.
- **`9: BSL`** | `[01001][src_4b][amt_4b][000]` | Shifts bits left by value in `amt` register.
- **`10: BSR`**| `[01010][src_4b][amt_4b][000]` | Shifts bits right logically by value in `amt` register.
- **`11: CMP`**| `[01011][src1_4b][src2_4b][000]` | Updates flags (`Z`, `G`, `S`) by evaluating `src1` against `src2`. Discards numerical math.

### 3. Immediate Constants & Movement Data
- **`12: LUI`**| `[01100][imm_8bit][000]` | Loads an 8-bit value into the upper byte of the temporary immediate register.
- **`13: LLI`**| `[01101][imm_8bit][000]` | Loads an 8-bit value into the lower byte of the temporary immediate register.
- **`22: MOV`**| `[10110][dest_4b][src_4b][000]` | Direct duplication copy from `src` register to `dest`.
- **`14: LDI`**| `[01110][dest_4b][0000000]` | Copies the full value built by LUI/LLI from the temporary immediate register to `dest`. Example: `LUI 0x12`, `LLI 0x34`, `LDI r9` loads `0x1234` into `r9`.

### 4. Control Execution Flow
*All branching structures inspect the target destination jump address from register `r12` (JTR).*
- **`28: JMP`**| Unconditional jump configuration.
- **`15: JZ`** | Jump if **Zero** flag active.
- **`16: JG`** | Jump if **Greater** flag active.
- **`17: JS`** | Jump if **Smaller/Sign** flag active.
- **`18: JO`** | Jump if **Overflow** flag active.
- **`19: JVB`**| Jump if **Vertical Blanking** phase active.
- **`23: JKR`**| Jump if **Key Ready** input flag active.

### 5. Memory Access & Hardware Register Instructions
- **`20: STR`**| Writes `src` register value into RAM address indexed by `r15` (MAR).
- **`21: LOAD`**| Reads RAM data indexed by `r15` (MAR) into `dest` register.
- **`31: GETPC`**| Reads the active PC tracking value into `r14` (SP).

### 6. Native Hardware Graphics Instructions
- **`25: SETX`**| `[11001][reg_id][0000000]` | Sets hardware internal `DRAW_X` coordinate (0–255) from GPR.
- **`26: SETY`**| `[11010][reg_id][0000000]` | Sets hardware internal `DRAW_Y` coordinate (0–191) from GPR.
- **`29: PLOT`**| `[11101][reg_id][0000000]` | Draws pixel at current `(X, Y)` using color value in GPR (`0x00` = black, `0xFF` = white; any nonzero value is drawn white).