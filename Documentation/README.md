# SIDDHCESNA-III documentation

Start here for an overview of the repository's architecture, tools, and
interactive workflow.

## Guides

- [Getting started](GettingStarted.md) — compile the tools into
  `Hardware/Binaries`, use the assembler prompt, and load a ROM in the emulator.
- [Graphics and keyboard input](GraphicsAndInput.md) — display coordinates,
  pixel plotting, keyboard MMIO, and the Pong frame drawing.
- [Instruction set architecture](InstructionSetArchitecture.md) — registers, flags, opcodes, and
  instruction encodings.
- [Assembly language reference](LanguageDocumentation.md) — syntax, labels,
  directives, and programming patterns.
- [Memory reservation map](MemoryReservation.md) — RAM regions and the
  keyboard-mapped input word.

## Example program

- [Pong source](../Toolchain/Programs/Polished/pong.asm) — two-player game
  using keyboard input and native pixel plotting.
- [Hardware binaries](../Hardware/Binaries) — ROM and hardware test examples.
- [Compiled SCESNA Assembler](../Toolchain/Assembler/assembler) and
  [compiled emulator](../Emulator/game) — executables stored beside their
  respective source directories.
- [Project README](../README.md) — project summary, controls, and a short
  build-and-run guide.
