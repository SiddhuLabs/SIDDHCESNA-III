# SIDDHCESNA-III

**A custom 16-bit computer, implemented as a Logisim circuit and brought to
life by a C++ emulator and assembly toolchain.**

<!-- Add a captured gameplay recording at Documentation/assets/pong-gameplay.gif. -->
![SIDDHCESNA-III Pong gameplay](Documentation/assets/pong-gameplay.gif)

SIDDHCESNA-III is a complete small-computer project: its hardware is laid out
as a Logisim circuit, its instruction set can be exercised in a software
emulator, and its assembler turns SCESNA assembly programs into ROM words.
The repository includes Pong as an example that uses the graphics and keyboard
interfaces.

## Project at a glance

| Part | Implementation | What it contains |
| --- | --- | --- |
| Digital hardware | [Logisim circuit](Hardware/Cpu.circ) | CPU datapath and control logic, registers, program counter, and program memory |
| Emulator | [C++ source](Emulator/main.cpp) | Instruction execution, RAM and ROM, keyboard input, display, and clock-paced execution |
| SCESNA Assembler | [Assembler source](Toolchain/Assembler/assembler.cpp) | SCESNA source assembly and binary, hexadecimal, and label views |
| Programs | [Assembly programs](Toolchain/Programs) | Pong and smaller examples for testing instructions and graphics |
| ROMs and hardware test data | [Hardware/Binaries](Hardware/Binaries) | Pong ROM and hardware test files |

## Logisim hardware implementation

Open [Hardware/Cpu.circ](Hardware/Cpu.circ) with Logisim Evolution to inspect
the processor circuit. The file contains a top-level `main` circuit and
reusable subcircuits for the `registerfile`, `registerwithreadenable`, and
`programcounter`.

The circuit describes the hardware side of the project: a clocked 16-bit
datapath, instruction decoding and control, the register bank, program
counter, and program memory. The top-level circuit exposes control and input
signals such as `clk`, `reset`, branch operations, and the keyboard keys. It is
the visual hardware counterpart to the instruction behavior implemented by
the emulator and documented in the [ISA reference](Documentation/ISA.md).

## Architecture and interfaces

The processor uses 16-bit registers and fixed-width 16-bit instructions. Each
instruction has a 5-bit opcode and 11 bits of operands. The 16 registers have
these architectural roles:

| Registers | Role |
| --- | --- |
| `r0`–`r11` | General-purpose registers |
| `r12` | Jump target register (`JTR`) |
| `r13` | ALU accumulator (`ACC`) |
| `r14` | Stack pointer (`SP`) |
| `r15` | Memory address register (`MAR`) |

ALU operations write results to `r13`. Conditional branches use `r12` as the
target and inspect the zero, greater, smaller, overflow, vertical blank, or key
ready flags. The opcode reference and instruction encodings are in the
[ISA document](Documentation/ISA.md).

The emulator models 65,536 16-bit RAM words. Address `0xFFFF` is reserved for
the current keyboard state. Bits 0–7 represent `W`, `A`, `F`, `D`, `S`, `Up`,
`E`, and `Down`, respectively; bits 8–15 are zero. The display is 256 × 192
pixels and uses the `SETX`, `SETY`, and `PLOT` instructions. See the
[memory map](Documentation/MemoryReservation.md) and
[graphics/input guide](Documentation/GraphicsAndInput.md) for details.

## C++ emulator

The emulator is implemented in [Emulator/main.cpp](Emulator/main.cpp), with
the arithmetic logic unit, flags, registers, and memory models in
[Emulator/Includes](Emulator/Includes).

The emulator loads a ROM file into its 16-bit instruction memory and executes
the instructions against a 16-bit register file and 65,536-word RAM. It
provides a 256 × 192 pixel display with `SETX`, `SETY`, and `PLOT`, and
refreshes the held-key bitfield at address `0xFFFF`. CPU cycles are paced
against the configured 4 MHz target while the display is rendered at 60 Hz.

When started without a ROM argument, the emulator asks for a `.hex` ROM path
in the terminal. It does not open the graphics window until a non-empty ROM
has loaded successfully. A missing, malformed, or empty file is rejected and
the emulator asks again.

## SCESNA Assembler

The SCESNA Assembler source is in
[Toolchain/Assembler](Toolchain/Assembler). Start the executable from the
repository root:

```sh
./Toolchain/Assembler/assembler
```

The terminal shows the SCESNA Assembler commands:

| Command | Purpose |
| --- | --- |
| `help` | Show the command list |
| `assemble [filename]` | Assemble a `.scesna` source file |
| `view bin` | Print assembled instructions as 16-bit binary words |
| `view hex` | Print assembled instructions as hexadecimal words |
| `view label` | Show labels and their instruction addresses |
| `exit` | Leave the assembler |

For example, enter:

```text
assemble Toolchain/Programs/Polished/pong.scesna
view label
view hex
```

The SCESNA Assembler prints one instruction word per line when viewing hex or
binary.
The emulator accepts these 16-bit words as ROM input. See the
[assembly language guide](Documentation/LanguageDocumentation.md) for syntax,
labels, directives, and programming patterns.

## Example program: Pong

[Pong's source](Toolchain/Programs/Polished/pong.scesna) demonstrates the
instruction set, memory-mapped keyboard input, and native pixel plotting. It
draws two paddles, a moving ball, and a center divider on the 256 × 192 screen.
When the ball passes a paddle, it returns to the center and play continues.

| Player | Move up | Move down |
| --- | --- | --- |
| Left paddle | `W` | `S` |
| Right paddle | `Up` | `Down` |

The emulator's keyboard bit layout and graphics instructions are described in
[Graphics and keyboard input](Documentation/GraphicsAndInput.md); the exact
memory regions are listed in the [memory map](Documentation/MemoryReservation.md).

## Documentation

- [Documentation index](Documentation/README.md)
- [Instruction set architecture](Documentation/ISA.md)
- [Assembly language reference](Documentation/LanguageDocumentation.md)
- [Graphics and keyboard input](Documentation/GraphicsAndInput.md)
- [Memory reservation map](Documentation/MemoryReservation.md)

## Build and run Pong

The following steps are deliberately interactive: compile each program beside
its source, use the SCESNA Assembler's console commands to inspect Pong's hex
output, save those words as a ROM, and enter the ROM's absolute path in the
emulator. No Makefile or build script is required.

Requirements: a C++17 compiler and, for the emulator, Raylib development
libraries. The linker flags below target the project's GNU/Linux environment.
Run all commands from the repository root.

### 1. Compile the SCESNA Assembler and emulator

```sh
g++ -std=c++17 -O2 -IToolchain/Assembler \
  Toolchain/Assembler/assembler.cpp \
  Toolchain/Assembler/Includes/parse.cpp \
  Toolchain/Assembler/Includes/machine.cpp \
  -o Toolchain/Assembler/assembler

g++ -std=c++17 -O2 Emulator/main.cpp \
  -o Emulator/game \
  -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

### 2. Assemble Pong in the SCESNA Assembler

Start it:

```sh
./Toolchain/Assembler/assembler
```

At the assembler prompt, enter:

```text
assemble Toolchain/Programs/Polished/pong.scesna
```

Wait for `assembly successful!`, then enter:

```text
view hex
```

Copy the printed `0xNNNN` instruction words, one per line, into
`Hardware/Binaries/pong.hex` using a text editor, replacing the previous ROM
contents. Save the file. `view label` can be used to inspect label addresses;
`view bin` prints binary instead of hexadecimal.

### 3. Load the ROM in the emulator

Start the emulator from its own directory:

```sh
cd Emulator
./game
```

At its terminal prompt, enter:

```text
/home/siddhu/Siddhu/SIDDHU_LABS/SIDDHCESNA-III/Hardware/Binaries/pong.hex
```

After the ROM loads, Raylib opens the display window. Play with **W/S** and
**Up/Down**; close the window to exit.
