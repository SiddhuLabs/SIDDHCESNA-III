# Graphics and keyboard input

This guide describes the emulator's 256 × 192 display and keyboard input port.
For opcode encodings, see the [ISA reference](ISA.md); for the full input
address map, see [MemoryReservation.md](MemoryReservation.md).

## Display coordinates and pixels

The display uses zero-based coordinates:

- `X` ranges from `0` to `255`, increasing left to right.
- `Y` ranges from `0` to `191`, increasing top to bottom.
- A plot with color register value `0` writes black; any nonzero value writes
  white.

The graphics instructions use internal draw-coordinate registers. `SETX`
updates the horizontal coordinate, `SETY` updates the vertical coordinate,
and `PLOT` writes one pixel at the currently selected coordinate:

```asm
// Plot a white pixel at (20, 30).
LUI 0
LLI 20
LDI r0
LUI 0
LLI 30
LDI r1
LUI 0
LLI 1
LDI r2

SETX r0
SETY r1
PLOT r2
```

`LLI` only replaces the low byte of the temporary immediate register; it
preserves the high byte. Clear the high byte with `LUI 0` before loading a
standalone small value when the previous high byte may be nonzero. See the
[immediate instruction documentation](ISA.md#3-immediate--data-movement).

## Keyboard input port

The emulator samples held keys and writes a bitfield to RAM address `0xFFFF`
once per emulated CPU cycle. A set bit means the corresponding key is held;
bits 8–15 are reserved and always zero.

| Bit | Key | Pong action |
| ---: | --- | --- |
| 0 | `W` | Left paddle up |
| 1 | `A` | Available to programs |
| 2 | `F` | Available to programs |
| 3 | `D` | Available to programs |
| 4 | `S` | Left paddle down |
| 5 | `Up` | Right paddle up |
| 6 | `E` | Available to programs |
| 7 | `Down` | Right paddle down |

Set `r15` (MAR) to `0xFFFF`, then execute `LOAD` to read the current key word:

```asm
LUI 0xFF
LLI 0xFF
LDI r15
LOAD r8
```

The value in `r8` can be tested with `AND` and a one-bit mask. For example,
mask `1` tests `W`; mask `16` tests `S`.

## Pong drawing cycle

The [Pong program](../Toolchain/Programs/Polished/pong.scesna) keeps the
previous object positions in registers, then repeats these operations:

1. Plot black pixels over the old ball and paddle locations.
2. Draw the vertical center divider at `X = 128`.
3. Read the keyboard word and update each paddle within the top and bottom
   screen limits.
4. Advance the ball, test for edge and paddle collisions, and reverse its
   velocity or reset it to center as needed.
5. Plot the new paddles and ball in white.
6. Wait for a software delay loop before starting the next game update.

The divider is redrawn once per game update. This restores pixels where an
erased ball or paddle temporarily overlapped the center line.

