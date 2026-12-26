# Getting started

The project has two interactive terminal programs:

1. The SCESNA Assembler reads `.scesna` source and displays instruction words.
2. The emulator asks for a ROM path, loads the program, and then opens its
   Raylib display window.

The assembler and emulator binaries live beside their source:

- SCESNA Assembler: [`Toolchain/Assembler/assembler`](../Toolchain/Assembler/assembler)
- Emulator: [`Emulator/game`](../Emulator/game)
- Pong source: [`Toolchain/Programs/Polished/pong.scesna`](../Toolchain/Programs/Polished/pong.scesna)
- Pong ROM: [`Hardware/Binaries/pong.hex`](../Hardware/Binaries/pong.hex)

## Requirements

- GNU/Linux and a C++17 `g++` compiler
- Raylib development headers and library
- OpenGL, pthread, dynamic-loader, real-time, and X11 libraries for linking

## Compile the programs

Run these commands from the repository root. The executables are written to
their original project locations. No Makefile or build script is used.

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

## Use the SCESNA Assembler

From the repository root, start the SCESNA Assembler:

```sh
./Toolchain/Assembler/assembler
```

At its prompt, assemble Pong:

```text
assemble Toolchain/Programs/Polished/pong.scesna
```

After `assembly successful!`, inspect labels or print the ROM words:

```text
view label
view hex
```

`view hex` prints one 16-bit word per line. Copy those words into
[`Hardware/Binaries/pong.hex`](../Hardware/Binaries/pong.hex), replacing its
previous contents. The emulator also accepts binary words and Logisim-style
`v2.0 raw` ROMs. Enter `help` in the assembler for its command list; enter
`exit` to leave it.

## Run the emulator

Change to the emulator directory and start the executable:

```sh
cd Emulator
./game
```

The emulator asks for the ROM path in the terminal:

```text
Enter path to .hex ROM file:
```

Enter the absolute path to the ROM. For this checkout, that is:

```text
/home/siddhu/Siddhu/SIDDHU_LABS/SIDDHCESNA-III/Hardware/Binaries/pong.hex
```

The Raylib window opens after a valid, non-empty ROM loads. If the file cannot
be opened or parsed, the emulator stays in the terminal and asks again. Pong
controls are **W/S** for the left paddle and **Up/Down** for the right paddle.
Close the Raylib window to exit; press `R` to reset the running program.

See the [graphics and keyboard guide](GraphicsAndInput.md) for the input
bitfield and display details.
