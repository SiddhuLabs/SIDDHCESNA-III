================================================================================
SIDDHCESNA-III ARCHITECTURE: MEMORY RESERVATION MAP

Total Addressable RAM: 64 KB (16-bit word-addressable space)
Word Size: 16-bit

MEMORY SEGMENT ALLOCATIONS

[0] Stack Memory
* Address Range: 0x0000 - 0x0FFF
* Decimal Range: 0 - 4095
* Size: 4 KB
* Pointer Register: r14 (SP - Stack Pointer)
* Purpose: Dynamic subroutine return address tracking, local variable storage,
and register preservation via PUSH/POP instructions.

[1] Runtime Storage
* Address Range: 0x1000 - 0xFFFE
* Decimal Range: 4096 - 65534
* Size: ~60 KB
* Purpose: Temporary runtime storage for variables, state, and other transient execution data.

[2] Memory-Mapped I/O (Keyboard)
* Address Range: 0xFFFF
* Decimal Range: 65535
* Size: 1 word
* Purpose: Hardware port mapped for reading active keyboard input states.
* Bit 0: W; bit 1: A; bit 2: F; bit 3: D; bit 4: S; bit 5: Up;
  bit 6: E; bit 7: Down. Bits 8-15 are always 0.
* The emulator refreshes this word once per CPU cycle.

Architecture Note:
* The reserved alignment gap is removed.
* Stack memory begins at address 0x0000 and runtime storage begins immediately after the 4 KB stack region.

ARCHITECTURAL REGISTER MAP REFERENCE

r0 - r11 : General Purpose Registers (GPR)

r12      : Jump Target Register (JTR) - Target addresses for JMP/Branching ops

r13      : Accumulator (ACC) - Default destination for ALU operations

r14      : Stack Pointer (SP) - Tracks top of Stack Memory segment

r15      : Memory Address Register (MAR) - Pointer for LOAD/STR/CALL operations

================================================================================